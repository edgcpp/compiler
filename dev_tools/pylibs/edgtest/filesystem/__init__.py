# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''Paths and inherited recordings and expectations for a test home.'''

import json
import re

from pathlib import Path, PurePosixPath
from typing import Any, Dict, List, Mapping, Optional, Tuple

from edgtest import runtest

_ParentMap = Mapping[str, Optional[str]]


def _validate_parent_cycles(parents: _ParentMap) -> None:
  '''Reject cycles among explicit parent relationships.'''
  for child in parents:
    seen = set()
    current: Optional[str] = child
    while current is not None:
      if current in seen:
        raise ValueError(
          f"Configuration inheritance cycle involving {current}"
        )
      seen.add(current)
      current = parents.get(current)


def _load_parents(data: Dict[str, Any]) -> Dict[str, Optional[str]]:
  '''Validate a test-home configuration without loading compiler binaries.'''
  names = {
    variant['name']
    for group in data.get('config', {}).values()
    for variant in group.get('variants', [])
  }
  default = data.get('default_config')
  if (not isinstance(default, str) or
      re.fullmatch(r'[A-Za-z0-9_-]+', default) is None or
      default not in names):
    raise ValueError('default_config must name a configured variant')
  parents = data.get('inheritance', {})
  if not isinstance(parents, dict):
    raise ValueError('inheritance must map configurations to parent names')
  if default in parents:
    raise ValueError(f"Default configuration {default} cannot have a parent")
  for child, parent in parents.items():
    for name in (child, parent):
      if (not isinstance(name, str) or
          re.fullmatch(r'[A-Za-z0-9_-]+', name) is None or
          name not in names):
        raise ValueError(f"Invalid inheritance configuration: {name!r}")
    if child == parent:
      raise ValueError(f"Configuration {child} cannot inherit itself")
  _validate_parent_cycles(parents)
  # Missing edges lead to the default root and cannot introduce cycles.
  result: Dict[str, Optional[str]] = {
    name: None if name == default else parents.get(name, default)
    for name in names
  }
  return result


def _find_recording(directory: Path, names: List[str]) -> Optional[Path]:
  return next(
    (
      directory / name
      for name in names
      if (directory / name).is_file()
    ),
    None
  )


class TestFileSystem:
  '''Read-only view of test-home paths and configuration inheritance.

  An already-read configuration can be supplied for a confined review or a
  specific Git revision. Otherwise the test home's configuration is read once.
  '''

  def __init__(self, test_home: Path, *,
               config: Optional[Dict[str, Any]] = None) -> None:
    self.test_home = test_home.resolve()
    config_path = self.test_home / '.edgy' / 'config.json'
    try:
      if config is None:
        with config_path.open('r', encoding = 'utf-8') as handle:
          config = json.load(handle)
      self._parents = _load_parents(config)
    except (ValueError, OSError) as ex:
      raise ValueError(f"{config_path}: {ex}") from ex
    self._config_chains: Dict[str, Tuple[str, ...]] = {}

  @property
  def tests_dir(self) -> Path:
    return self.test_home / 'tests'

  @property
  def expectations_dir(self) -> Path:
    return self.test_home / 'expectations'

  @property
  def default_config(self) -> str:
    return next(
      name for name, parent in self._parents.items() if parent is None
    )

  @property
  def configs(self) -> List[str]:
    return list(self._parents)

  def get_config_chain(self, config: str) -> List[str]:
    '''Return config and its ancestors, nearest first, as a fresh list.

    Chains are cached lazily for this view's fixed configuration.
    '''
    cached_chain = self._config_chains.get(config)
    if cached_chain is not None:
      return list(cached_chain)
    config_chain: List[str] = []
    current = config
    while current not in config_chain:
      config_chain.append(current)
      parent = self._parents[current]
      if parent is None:
        self._config_chains[config] = tuple(config_chain)
        return config_chain
      current = parent
    cycle = ' -> '.join(config_chain + [current])
    raise ValueError(f"Configuration inheritance cycle: {cycle}")

  def get_parent_config_name(self, config: str) -> Optional[str]:
    return self._parents[config]

  def _recording_prefixes(self, config: str) -> List[str]:
    return [*self.get_config_chain(config)[:-1], 'default']

  def get_recording_possible_names(self, config: str, case_number: int,
                                   command_number: int) -> List[str]:
    '''Return command recording names in lookup order, own then ancestors'.

    The default configuration uses the "default" prefix. These are candidate
    names; the corresponding files need not exist.
    '''
    assert case_number >= 1, 'case numbers start at 1'
    assert command_number >= 1, 'command numbers start at 1'
    return [
      f"{prefix}.{case_number}.{command_number}.txt"
      for prefix in self._recording_prefixes(config)
    ]

  def get_matches_possible_names(self, config: str,
                                 case_number: int) -> List[str]:
    '''Return match-report recording names in own-to-root lookup order.

    The default configuration uses the "default" prefix. These are candidate
    names; the corresponding files need not exist.
    '''
    assert case_number >= 1, 'case numbers start at 1'
    return [
      f"{prefix}.{case_number}.matches.txt"
      for prefix in self._recording_prefixes(config)
    ]

  def get_output_filename(self, config: str, case_number: int,
                          command_number: int) -> str:
    '''Return the filename for writing config's own command recording.

    The default configuration uses the "default" prefix.
    '''
    return self.get_recording_possible_names(
      config,
      case_number,
      command_number
    )[0]

  def get_matches_filename(self, config: str, case_number: int) -> str:
    '''Return the filename for writing config's own match-report recording.

    The default configuration uses the "default" prefix.
    '''
    return self.get_matches_possible_names(config, case_number)[0]

  def get_recordings_dir(self, test_path: Path) -> Path:
    '''Return the test's recording directory, whether or not it exists.

    Accept a path relative to tests_dir or an absolute patched-test path.
    '''
    return runtest.get_assoc_recordings_path(self.tests_dir / test_path)

  def get_recording_path(self, test_path: Path, config: str, case_number: int,
                         command_number: int) -> Path:
    '''Return the destination for writing config's own command recording.

    The path need not exist. Ancestor recordings do not affect the destination;
    use find_recording to locate an existing applicable recording for reading.
    '''
    return self.get_recordings_dir(test_path) / self.get_output_filename(
      config,
      case_number,
      command_number
    )

  def get_matches_path(self, test_path: Path, config: str,
                       case_number: int) -> Path:
    '''Return the destination for writing config's own match-report recording.

    The path need not exist. Ancestor recordings do not affect the destination;
    use find_matches to locate an existing applicable recording for reading.
    '''
    return self.get_recordings_dir(test_path) / self.get_matches_filename(
      config,
      case_number
    )

  def find_recording(self, test_path: Path, config: str, case_number: int,
                     command_number: int) -> Optional[Path]:
    '''Find an existing command recording applicable to config, or return None.

    Search config's own recording first, then its ancestors nearest first,
    ending with the default recording. The result may belong to an ancestor;
    use get_recording_path for the destination when writing a new recording.
    '''
    return _find_recording(
      self.get_recordings_dir(test_path),
      self.get_recording_possible_names(config, case_number, command_number)
    )

  def find_matches(self, test_path: Path, config: str,
                   case_number: int) -> Optional[Path]:
    '''Find an existing match report applicable to config, or return None.

    Search config's own recording first, then its ancestors nearest first,
    ending with the default recording. The result may belong to an ancestor;
    use get_matches_path for the destination when writing a new recording.
    '''
    return _find_recording(
      self.get_recordings_dir(test_path),
      self.get_matches_possible_names(config, case_number)
    )

  def get_expectation_paths(
                        self,
                        config: str,
                        suite: str, *,
                        expectations_dir: Optional[Path] = None) -> List[Path]:
    '''Return own and ancestor expectation paths, nearest first.'''
    directory = (self.expectations_dir if expectations_dir is None else
                 expectations_dir)
    return [
      directory / name / f"{suite}.log"
      for name in self.get_config_chain(config)
    ]

  def is_input_for_config(self, path: PurePosixPath, config: str) -> bool:
    '''Return whether a run of config can read the test-home-relative path.'''
    config_chain = self.get_config_chain(config)
    parent = path.parent.name
    if parent.startswith('.') and parent.endswith('.rto'):
      # Only the default configuration's recordings are named "default."; its
      # own name is never consulted.
      prefixes = ['default.', *(f"{name}." for name in config_chain[:-1])]
      return path.name.startswith(tuple(prefixes))
    if (len(path.parts) >= 3 and
        path.parts[0] in ('expectations', 'flakey-tests')):
      configs = (config_chain if path.parts[0] == 'expectations' else
                 [config, config_chain[-1]])
      return path.parts[1] in configs
    return True


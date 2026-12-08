#!/usr/bin/env python3

# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''Exercise the built UI, server, and edgy-review with synthetic run files.'''

import argparse
import difflib
import io
import json
import os
import signal
import socket
import subprocess
import sys
import tarfile
import time
import uuid

from contextlib import ExitStack, contextmanager
from pathlib import Path
from typing import Iterator

from playwright.sync_api import expect, sync_playwright


SERVICE = Path(__file__).resolve().parents[1]
REPO = SERVICE.parents[2]
TITLE = 'AcknowlEDG browser smoke test'
TESTS = ['first.sft.cpp', 'second.sft.cpp', 'deleted.sft.cpp']


def free_port() -> int:
  with socket.socket() as sock:
    sock.bind(('127.0.0.1', 0))
    return sock.getsockname()[1]


def synthesize_results(home: Path) -> Path:
  '''Make a private test home; never read or write the real test results.'''
  (home / '.edgy').mkdir(parents = True)
  (home / '.edgy' / 'config.json').write_text(
    json.dumps({
      'default_config': 'smoke',
      'config': {'c': {'variants': [{'name': 'smoke'}]}},
    }),
    encoding = 'utf-8'
  )
  suite = home / 'tests' / 'smoke'
  suite.mkdir(parents = True)
  config = home / 'runs' / 'synthetic' / 'smoke'
  (config / 'smoke').mkdir(parents = True)
  statuses = ''
  for name in TESTS:
    deleted = name == 'deleted.sft.cpp'
    source = f"int {name.split('.')[0]};\n"
    if not deleted:
      (suite / name).write_text(source, encoding = 'utf-8')
    statuses += (
      f"- smoke/{name} cp:default:DELETED:\n" if deleted else
      f"+ smoke/{name} cp:default:PASS--OUTPUT MISMATCH:\n"
    )
    output = f"synthetic output for {name}\n"
    previous = f"previous output for {name}\n"
    diff = ''.join(difflib.unified_diff(
      previous.splitlines(keepends = True),
      [] if deleted else output.splitlines(keepends = True),
      fromfile = 'expected',
      tofile = 'observed'
    ))
    metadata = {'cases': [{'commands': [{'command': 'synthetic compiler'}]}]}
    members = {
      'metadata.json': json.dumps(metadata),
      'cases/1/1/output.txt': previous if deleted else output,
      'cases/1/1/change.diff': diff,
    }
    if deleted:
      metadata['deleted'] = True
      members['metadata.json'] = json.dumps(metadata)
      members['source.txt'] = source
    artifact = config / 'smoke' / name.replace('.cpp', '.rt.tar.gz')
    with tarfile.open(artifact, 'w:gz') as tar:
      for member, text in members.items():
        data = text.encode('utf-8')
        info = tarfile.TarInfo(member)
        info.size = len(data)
        tar.addfile(info, io.BytesIO(data))
  (config / 'changes.elist').write_text(
    ''.join(f"smoke/{name}\n" for name in TESTS),
    encoding = 'utf-8'
  )
  (config / 'changes.elog').write_text(statuses, encoding = 'utf-8')
  (config / 'regressions.elog').write_text(
    statuses.splitlines(keepends = True)[1],
    encoding = 'utf-8'
  )
  return config.parent


@contextmanager
def process(command: list[str], cwd: Path, env: dict[str, str],
            log: Path) -> Iterator[subprocess.Popen[bytes]]:
  with log.open('w', encoding = 'utf-8') as handle:
    child = subprocess.Popen(
      command,
      cwd = cwd,
      env = env,
      stdout = handle,
      stderr = subprocess.STDOUT,
      start_new_session = True
    )
    try:
      yield child
    finally:
      # Kill the entire group, including Hypercorn's worker and CLI helpers.
      try:
        os.killpg(child.pid, signal.SIGTERM)
      except ProcessLookupError:
        pass
      try:
        child.wait(timeout = 5)
      except subprocess.TimeoutExpired:
        os.killpg(child.pid, signal.SIGKILL)
        child.wait(timeout = 5)


def wait_for_port(child: subprocess.Popen[bytes], port: int) -> None:
  deadline = time.monotonic() + 30
  while time.monotonic() < deadline:
    assert child.poll() is None, 'Service exited during startup; see logs'
    try:
      with socket.create_connection(('127.0.0.1', port), timeout = 1):
        return
    except OSError:
      time.sleep(0.1)
  raise TimeoutError(f"Service did not listen on port {port}; see logs")


def run(output: Path) -> None:
  output.mkdir(parents = True, exist_ok = True)
  home = output / 'test-home'
  run_dir = synthesize_results(home)
  # The production bundle points to this loopback API URL (see README).
  api_port = 2727
  ui_port = free_port()
  review_id = str(uuid.uuid4())
  env = {
    **os.environ,
    'PYTHONPATH': str(REPO / 'dev_tools' / 'pylibs'),
    'PATH': f"{REPO / 'dev_tools' / 'bin'}{os.pathsep}{os.environ['PATH']}",
    'EDG_TEST_HOME': str(home),
    'EDG_ACKNOWLEDG_API_KEY': 'local-e2e-key',
    'PYTHONUNBUFFERED': '1',
  }
  with ExitStack() as stack:
    server = stack.enter_context(process(
      [
        sys.executable,
        '-m',
        'hypercorn',
        '--bind',
        f"127.0.0.1:{api_port}",
        'acknowledg_server:app',
      ],
      SERVICE / 'server',
      env,
      output / 'server.log'
    ))
    wait_for_port(server, api_port)
    client = stack.enter_context(process(
      [
        str(SERVICE / 'client' / 'node_modules' / '.bin' / 'vite'),
        'preview',
        '--host',
        '127.0.0.1',
        '--port',
        str(ui_port),
        '--strictPort',
      ],
      SERVICE / 'client',
      env,
      output / 'client.log'
    ))
    wait_for_port(client, ui_port)
    publisher = stack.enter_context(process(
      [
        sys.executable,
        str(REPO / 'dev_tools' / 'bin' / 'edgy-review'),
        '--root',
        str(run_dir),
        '--id',
        review_id,
        '--name',
        TITLE,
        '--api-host',
        '127.0.0.1',
        '--api-port',
        str(api_port),
      ],
      REPO,
      env,
      output / 'publisher.log'
    ))
    playwright = stack.enter_context(sync_playwright())
    browser = playwright.chromium.launch()
    stack.callback(browser.close)
    context = browser.new_context(viewport = {'width': 1440, 'height': 1000})
    context.set_default_timeout(15000)
    context.tracing.start(screenshots = True, snapshots = True, sources = True)
    page = context.new_page()
    errors = []
    page.on('pageerror', lambda error: errors.append(str(error)))
    page.on(
      'console',
      lambda msg: errors.append(msg.text) if msg.type == 'error' else None
    )
    base_url = f"http://127.0.0.1:{ui_port}"
    expect.set_options(timeout = 15000)
    try:
      print('Discovering the CLI-published review', flush = True)
      page.goto(base_url)
      page.get_by_role('link', name = TITLE, exact = True).click()
      sidebar = page.locator('.sidebar')
      sidebar.get_by_text(f"smoke/{TESTS[0]}", exact = True).click()
      content = page.locator('.content')
      expect(content).to_contain_text(f"previous output for {TESTS[0]}")
      expect(content).to_contain_text(f"synthetic output for {TESTS[0]}")

      print('Reading raw output, source, and current diff', flush = True)
      page.get_by_role('button', name = 'Raw Output', exact = True).click()
      expect(content).to_contain_text('synthetic compiler')
      expect(content).to_contain_text(f"synthetic output for {TESTS[0]}")
      expect(content).not_to_contain_text('previous output')
      page.get_by_role('button', name = 'Source', exact = True).click()
      expect(content).to_contain_text('int first;')
      page.get_by_role('button', name = 'Current Diff', exact = True).click()
      expect(content).to_contain_text(f"synthetic output for {TESTS[0]}")

      print('Reviewing a deleted test', flush = True)
      sidebar.get_by_text('smoke/deleted.sft.cpp', exact = True).click()
      expect(sidebar.locator('.test-status-container').filter(
        has_text = 'smoke/deleted.sft.cpp'
      )).to_contain_text('DELETED')
      expect(content).to_contain_text('Deleted test.')
      expect(page.get_by_role(
        'button', name = 'Current Diff', exact = True
      )).to_have_count(0)
      expect(page.get_by_role(
        'button', name = 'Update recording', exact = True
      )).to_have_count(0)
      page.get_by_role('button', name = 'Source', exact = True).click()
      expect(content).to_contain_text('int deleted;')
      page.get_by_role('button', name = 'Raw Output', exact = True).click()
      expect(content).to_contain_text('previous output for deleted.sft.cpp')
      sidebar.get_by_text(f"smoke/{TESTS[0]}", exact = True).click()
      page.get_by_role('button', name = 'Static Diff', exact = True).click()

      print('Navigating tests and status lists', flush = True)
      page.get_by_role('button', name = 'Next test', exact = True).click()
      expect(content).to_contain_text(f"synthetic output for {TESTS[1]}")
      page.get_by_role('button', name = 'Previous test', exact = True).click()
      expect(content).to_contain_text(f"synthetic output for {TESTS[0]}")
      page.get_by_role('button', name = 'Test status list').click()
      page.get_by_role('option', name = 'Regressions List').click()
      expect(sidebar).to_contain_text(f"smoke/{TESTS[1]}")
      expect(sidebar).not_to_contain_text(f"smoke/{TESTS[0]}")

      print('Reconnecting and checking continued service', flush = True)
      page.reload()
      expect(content).to_contain_text(f"synthetic output for {TESTS[0]}")
      page.goto(base_url)
      page.get_by_role('link', name = TITLE, exact = True).click()
      sidebar.get_by_text(f"smoke/{TESTS[1]}", exact = True).click()
      expect(content).to_contain_text(f"synthetic output for {TESTS[1]}")
      for child in [server, client, publisher]:
        assert child.poll() is None, 'Service or publisher exited; see logs'
      assert len(errors) == 0, '\n'.join(errors)
      print('AcknowlEDG E2E passed', flush = True)
    except BaseException:
      page.screenshot(path = str(output / 'failure.png'), full_page = True)
      raise
    finally:
      (output / 'browser-errors.json').write_text(
        json.dumps(errors, indent = 2),
        encoding = 'utf-8'
      )
      context.tracing.stop(path = str(output / 'trace.zip'))
      context.close()


if __name__ == '__main__':
  parser = argparse.ArgumentParser(description = __doc__)
  parser.add_argument('--output', type = Path, required = True)
  run(parser.parse_args().output.resolve())

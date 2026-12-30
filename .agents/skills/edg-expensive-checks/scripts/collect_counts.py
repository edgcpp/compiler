#!/usr/bin/env python3
"""Extract expensive-check totals directly from an edgy run directory."""

import argparse
import csv
import math
from pathlib import Path
import re
import tarfile


ALARM = re.compile(
  r'Expensive check alarm: (\w+)\n'
  r'  Average work: [^\n]+\n'
  r'  Total work: +([\d,]+) operations +\(minimum: [\d,]+\)\n'
  r'  Invocations: +([\d,]+)\n'
)
CASE_OUTPUT = re.compile(r'cases/\d+/\d+/output\.txt')


def read_counts(artifact, case, data):
  """Preserve separate reports from repeated compiler invocations."""
  for match in ALARM.finditer(data.decode('utf-8', errors = 'replace')):
    name, iterations, calls = match.groups()
    iterations = int(iterations.replace(',', ''))
    calls = int(calls.replace(',', ''))
    if calls == 0:
      raise ValueError(f'Zero invocation count in {artifact}: {case}')
    yield {
      'artifact': artifact,
      'case': case,
      'check': name,
      'iterations': iterations,
      'calls': calls,
      'ratio': iterations / calls,
    }


def collect_counts(source):
  """Read case outputs once, excluding duplicate reports in diff files."""
  for path in sorted(source.rglob('*.rt.tar.gz')):
    artifact = str(path.relative_to(source))
    with tarfile.open(path) as archive:
      for member in archive.getmembers():
        if member.isfile() and CASE_OUTPUT.fullmatch(member.name):
          yield from read_counts(
            artifact,
            member.name,
            archive.extractfile(member).read()
          )


def percentile(values, fraction):
  """Return the nearest-rank percentile of an already sorted sample."""
  return values[max(0, math.ceil(len(values) * fraction) - 1)]


def main():
  parser = argparse.ArgumentParser(description = __doc__)
  parser.add_argument('runs_dir', type = Path)
  parser.add_argument('--csv', required = True, type = Path)
  args = parser.parse_args()
  if not args.runs_dir.is_dir():
    parser.error('runs_dir must be an edgy run directory')
  rows = list(collect_counts(args.runs_dir))
  if not rows:
    parser.error('No alarm records found; check limits and configuration')
  with args.csv.open('w', newline = '', encoding = 'utf-8') as stream:
    writer = csv.DictWriter(
      stream,
      fieldnames = list(rows[0]),
      lineterminator = '\n'
    )
    writer.writeheader()
    writer.writerows(rows)
  print('check,samples,iterations_p50,iterations_p99,iterations_max,'
        'ratio_p50,ratio_p99,ratio_max')
  for name in sorted({row['check'] for row in rows}):
    group = [row for row in rows if row['check'] == name]
    totals = sorted(row['iterations'] for row in group)
    ratios = sorted(row['ratio'] for row in group)
    print(f'{name},{len(group)},{percentile(totals, 0.5)},'
          f'{percentile(totals, 0.99)},{totals[-1]},'
          f'{percentile(ratios, 0.5):.6g},'
          f'{percentile(ratios, 0.99):.6g},{ratios[-1]:.6g}')


if __name__ == '__main__':
  main()

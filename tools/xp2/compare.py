"""Compare saved XP2 address sets without running either compiler."""
import argparse
import csv
from pathlib import Path

import ports
import track


def windows_delta(before, after, focused=()):
    if before['dll'] != after['dll'] or before['scope'] != after['scope']:
        raise ValueError('Windows target or scope changed')
    previous = set(before['matches']).union(focused)
    current = set(after['matches'])
    if not (previous | current).issubset(after['scope']):
        raise ValueError('addresses outside the Windows inventory')
    return current - previous, previous - current


def compare_windows(before, after, focused, destination):
    extra = set()
    if focused:
        with focused.open(encoding='utf-8-sig', newline='') as stream:
            extra = {row['2024 RVA'] for row in csv.DictReader(stream)}
    gained, lost = windows_delta(before, after, extra)
    print(f"Windows {len(after['matches']):,} / {len(after['scope']):,} (+{len(gained)} -{len(lost)})")
    reg_gained, reg_lost = ports.windows_delta(before, after)
    if 'registered' in after:
        current = sum(ok for _, ok in after['registered'].values())
        delta = f' (+{len(reg_gained)} -{len(reg_lost)})' if 'registered' in before else ''
        print(f"Windows source subset {current:,} / {len(after['registered']):,}{delta}")
    with destination.open('w', newline='') as stream:
        writer = csv.writer(stream)
        writer.writerow(['Change', '2024 RVA', 'Previous match'])
        for kind, addresses in [('lost', lost), ('gained', gained), ('registered loss', reg_lost - lost)]:
            for address in sorted(addresses, key=lambda key: int(key, 16)):
                source = 'full' if address in before['matches'] else ('focused' if address in extra else '')
                writer.writerow([kind, address, source])
    return bool(lost or reg_lost)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--linux', nargs=2, metavar=('BEFORE', 'AFTER'), type=Path)
    parser.add_argument('--windows', nargs=2, metavar=('BEFORE', 'AFTER'), type=Path)
    parser.add_argument('--focused', type=Path, help='CSV of additional verified Windows matches before the change')
    parser.add_argument('--fail-on-regression', action='store_true')
    args = parser.parse_args()
    if not (args.windows or args.linux) or (args.focused and not args.windows):
        parser.error('select one or both targets, using --focused only with --windows')
    lost = False
    if args.linux:
        before, after = (track.read(p)['linux'] for p in args.linux)
        lost = track.report({'linux': after}, {'linux': before})
    if args.windows:
        before, after = map(track.read, args.windows)
        lost |= compare_windows(before, after, args.focused, track.REPORTS / 'windows-addresses.csv')
    if lost and args.fail_on_regression:
        raise SystemExit(1)


if __name__ == '__main__':
    main()

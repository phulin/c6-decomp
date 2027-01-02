"""Run XP2 tools from the repository root. All output paths are relative to target/xp2."""
import argparse
import os
import subprocess
import sys

from workspace import ROOT, TOOLS, WORK, prepare


def main():
    tests = ROOT / 'tests/xp2'
    commands = {p.stem: p for p in [*TOOLS.glob('win*.py'), *tests.glob('check_*.py'),
                                    *(TOOLS / (n + '.py') for n in (
                                        'track', 'build_linux', 'build_windows', 'linmatch', 'outline',
                                        'pch', 'ub', 'align', 'compare', 'registered', 'ports'))]
                if 'if __name__' in p.read_text()}
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=['prepare', 'test', 'names', *sorted(commands)])
    parser.add_argument('args', nargs=argparse.REMAINDER)
    options = parser.parse_args()
    prepare()
    env = dict(os.environ, PYTHONPATH=os.pathsep.join([str(TOOLS), str(tests)]))

    def run(*args):
        subprocess.run([sys.executable, '-B', *args], cwd=WORK, env=env, check=True)

    if options.command == 'prepare':
        return
    if options.command == 'test':
        run('-m', 'unittest', 'discover', '-s', 'tests', '-p', 'test_*.py', *options.args)
    elif options.command == 'names':
        for name in ('winevidence', 'wininterpolate', 'winnames', 'wincross', 'winregions',
                     'wingraph', 'winobjectgraph'):
            run(commands[name], '--build')
        run(commands['winname_report'], '--objects', '--export', 'matches/updated-report')
        run(commands['winreview'])
        run(commands['winreview_audit'])
    else:
        run(commands[options.command], *options.args)


if __name__ == '__main__':
    try:
        main()
    except subprocess.CalledProcessError as error:
        sys.exit(error.returncode)

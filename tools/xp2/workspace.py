"""Keep generated sources, object files and comparison databases in target/xp2."""
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TOOLS = ROOT / 'tools/xp2'
WORK = ROOT / 'target/xp2'
DATA = ROOT / 'data/xp2'


def eastl_flags():
    flags = ROOT / 'target/cpp/eastl-probe-flags.txt'
    if not flags.is_file():
        raise SystemExit('Configure the Debug build in target/cpp first (see tools/xp2/README.md).')
    return flags.read_text().splitlines()


def ios_header(original):
    # The two basic_ios members have out-of-line bodies in XP2.
    data = original.read_bytes()
    for declaration in (b'virtual __CLR_OR_THIS_CALL ~basic_ios() _NOEXCEPT',
                        b'__CLR_OR_THIS_CALL basic_ios()'):
        token = b'\t' + declaration
        if data.count(token) != 1:
            raise ValueError(f'Unexpected VS2015 ios header at {original}')
        data = data.replace(token, b'\t__declspec(noinline) ' + declaration)
    dest = WORK / 'stl/ios'
    if not dest.exists() or dest.read_bytes() != data:
        dest.write_bytes(data)


def prepare():
    for name in ('un', 'matches', 'stl'):
        (WORK / name).mkdir(exist_ok=True, parents=True)
    flags = eastl_flags()
    links = {
        'src': ROOT / 'src', 'au': ROOT / 'src/au', 'tests': ROOT / 'tests/xp2',
        'shim.h': ROOT / 'src/Reconstruction/shim.h',
        'linshim.h': ROOT / 'src/Reconstruction/linshim.h',
        'eastl': ROOT / 'third_party/eastl',
        'eabase': Path(flags[flags.index('-isystem') + 1]),
    }
    # The comparison cache hashes the same scripts and manifests that the
    # subprocesses read. Relative links also work when invoked from Ninja.
    for path in [*DATA.iterdir(), *TOOLS.glob('*.py')]:
        links[path.name] = path
    for name, source in links.items():
        dest = WORK / name
        if dest.is_symlink() and dest.resolve() != source.resolve():
            dest.unlink()
        if not dest.is_symlink():
            dest.symlink_to(os.path.relpath(source, WORK))
    ios = ROOT.parent / 'vs2015-toolchain/vc/include/ios'
    if ios.is_file():
        ios_header(ios)

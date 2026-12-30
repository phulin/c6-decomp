"""Archive all active objects and audit unresolved symbols at shared-library link time."""
import os
from pathlib import Path
import re
import subprocess

from linmatch import IMAGE
import run


def symbols(path, flag):
    out = subprocess.check_output(['nm', '-D', flag, '-P', path], text=True)
    return {line.split()[0].split('@')[0] for line in out.splitlines()}


def linux(paths):
    folder = paths[0].parent
    names = [p.name for p in paths]
    archive = folder / 'XP2.a'
    # Start a new archive to avoid retaining members removed from the manifest.
    tmp = archive.with_suffix('.a.tmp')
    tmp.unlink(missing_ok=True)
    subprocess.run(['llvm-ar-18', 'rcs', tmp, *names], cwd=folder, check=True)
    tmp.replace(archive)
    library = folder / 'libGameCore_XP2.so'
    subprocess.run(['cc', '-shared', '-Wl,-S', '-o', library, *names], cwd=folder, check=True)
    extra = symbols(library, '-u') - symbols(IMAGE, '-u')
    unresolved = extra - symbols(IMAGE.parent / 'Civ6', '--defined-only')
    (folder / 'extra-imports.txt').write_text(''.join(s+'\n' for s in sorted(unresolved)))
    print('Linux shared link completed, extra imports', len(extra),
          'excluding host exports', len(unresolved), flush=True)
    return sorted(unresolved)


ASSETS = run.ROOT.parent / 'c6-assets'
DEPENDENCIES = [ASSETS / 'Base/Binaries/Win64Steam' / (name + '_FinalRelease.dll')
                for name in ('DatabaseDLL', 'HavokScript', 'Localization')]
TOOLS = run.ROOT.parent / 'vs2015-toolchain'
VC = TOOLS / 'vc/lib/amd64'
UCRT = TOOLS / 'kits/10/Lib/10.0.10240.0/ucrt/x64'
SDK = TOOLS / 'kits/8.1/Lib/winv6.3/um/x64'
RUNTIME = [VC / name for name in ('msvcrt.lib', 'msvcprt.lib', 'vcruntime.lib', 'oldnames.lib')]
RUNTIME += [UCRT / 'ucrt.lib', SDK / 'kernel32.Lib', SDK / 'Ole32.Lib']


def imports(dll, folder):
    exports = subprocess.check_output(['llvm-readobj-18', '--coff-exports', dll], text=True)
    names = re.findall(r'^  Name: (\S+)$', exports, re.M)
    if not names:
        raise ValueError(f'No exports found for {dll}')
    definition = folder / (dll.stem + '.def')
    definition.write_text(f'LIBRARY {dll.name}\nEXPORTS\n' + '\n'.join(names) + '\n')
    lib = definition.with_suffix('.lib')
    subprocess.run(['llvm-dlltool-18', '-m', 'i386:x86-64', '-d', definition, '-l', lib], check=True)
    return lib.name


def windows(paths):
    folder = paths[0].parent
    tools = TOOLS
    libs = [VC, UCRT, SDK]
    env = dict(os.environ, WINEPREFIX=str(tools / 'wine'), WINEDEBUG='-all', WINEARCH='win64',
               LIB=';'.join(run.w(str(d)) for d in libs))
    (folder / 'active.rsp').write_text(''.join(f'"{p.name}"\n' for p in paths) + "../_pch0.obj\n")

    def invoke(tool, *args):
        with (folder / (tool + '.log')).open('wb') as log:
            return subprocess.run(['/usr/lib/wine/wine64', tools / f'vc/bin/amd64/{tool}.exe',
                                   '/nologo', *args, '@active.rsp'], cwd=folder, env=env,
                                  stdout=log, stderr=subprocess.STDOUT)

    tmp = folder / 'XP2.tmp.lib'
    tmp.unlink(missing_ok=True)
    invoke('lib', '/OUT:' + tmp.name).check_returncode()
    tmp.replace(folder / 'XP2.lib')
    library = folder / 'GameCore_XP2.dll'
    library.unlink(missing_ok=True)
    # Keep even unused compiled code in this audit. Let the /MD objects
    # select VS2015's normal DLL startup, C runtime and C++ libraries.
    result = invoke('link', '/DLL', '/MACHINE:X64', '/OPT:NOREF',
                    '/OUT:' + library.name, '/EXPORT:EXP_GetTelemetrySessionHash',
                    'kernel32.lib', 'ole32.lib',
                    *(imports(p, folder) for p in DEPENDENCIES))
    log = (folder / 'link.log').read_text(encoding='latin1')
    missing = set(re.findall(r'unresolved external symbol (.*?)(?: referenced in function |$)', log, re.M))
    errors = set(re.findall(r'error (LNK\d+)', log))
    if result.returncode and (not missing or errors - {'LNK2001', 'LNK2019', 'LNK1120'}):
        raise RuntimeError(f'Unexpected link failure {errors}, see {folder}/link.log')
    (folder / 'unresolved.txt').write_text(''.join(s+'\n' for s in sorted(missing)))
    print('Windows library archived, unresolved DLL symbols', len(missing), flush=True)
    return sorted(missing)

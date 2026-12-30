"""Compile and run the Windows tests with VS2015 and Wine."""
from concurrent.futures import ThreadPoolExecutor
import os
import shutil
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

ROOT = Path.cwd()
import build_windows
import link_xp2
import run


def compile_test(build, sources, output, flags=(), libs=()):
    base = [f for f in run.FL if f not in ('/c', '/O2', '/Ob2', '/FIcompiler.h')]
    subprocess.run([run.CL, *base, *flags, '/Od', '/EHsc',
                    '/FI' + run.w(str(ROOT / 'compiler.h')),
                    *(run.w(str(source)) for source in sources), '/Fe' + output, '/link',
                    '/OPT:REF', 'kernel32.lib', 'ole32.lib', *libs],
                   cwd=build, check=True)


def build_and_run(build, sources, libs=()):
    name = sources[0].stem + '.exe'
    compile_test(build, sources, name, libs=libs)
    tools = link_xp2.TOOLS
    env = dict(os.environ, WINEPREFIX=str(tools / 'wine'), WINEDEBUG='-all')
    subprocess.run(['/usr/lib/wine/wine64', name], cwd=build, env=env, check=True)
    print(name, 'passed', flush=True)


def check_library(build):
    # Compile the library independently so the test only pulls in game code
    # it actually uses. In particular it does not depend on XP2 initialization.
    names = ['CivTech/SDKSources/EASTL/source/allocator.cpp',
             'CivTech/Libs/Crypto/Common/Crypto_Crc32.cpp',
             'CivTech/Libs/FileSystem/Common/Path_Builder.cpp',
             'CivTech/Libs/Serialization/Common/Serialization_IOStreams.cpp',
             'CivTech/Libs/Platform/Common/Platform_String.cpp',
             'CivTech/Libs/Platform/Common/Platform_StringCommon.cpp',
             'CivTech/Libs/Platform/Common/Platform_Memory.cpp',
             'CivTech/Libs/Platform/Common/Platform_MemoryBuffer.cpp']
    for folder in ('DataVariant', 'Math/Common', 'AutoVariable', 'Platform/Windows', 'String/Common'):
        names.extend(p.relative_to(ROOT / 'src').as_posix()
                     for p in sorted((ROOT / 'src/CivTech/Libs' / folder).glob('*.cpp')))

    def compile_object(name):
        target = build / (name.replace('/', '_') + '.obj')
        _, rc, log, _ = run.run(name, str(target))
        if rc != 0:
            raise RuntimeError(log)
        return target

    with ThreadPoolExecutor(8) as pool:
        objects = list(pool.map(compile_object, names))
    objects += build_windows.eastl_objects()
    libs = [run.w(str(obj)) for obj in objects]
    build_and_run(build, [ROOT / 'tests/Platform/WindowsLibrary.cpp'], libs=libs)
    check_database(build, compile_object)
    summary = compile_object('Civ6/Src/GameCore/Shared/GameSummary_Repository.cpp')
    libs = []
    for dll in link_xp2.DEPENDENCIES:
        shutil.copyfile(dll, build / dll.name)
        libs.append(link_xp2.imports(dll, build))
    build_and_run(build, [ROOT / 'tests/GameCore/WindowsSummary.cpp'],
                  libs=[run.w(str(summary)), *libs])


def check_registry(build):
    dll = next(d for d in link_xp2.DEPENDENCIES if d.name == 'HavokScript_FinalRelease.dll')
    shutil.copyfile(dll, build / dll.name)
    build_and_run(build, [ROOT / 'tests/Lua/Registry.cpp', ROOT / 'src/CivTech/Libs/Lua/Lua_Types.cpp'],
                  libs=[link_xp2.imports(dll, build)])


def check_database(build, compile_object):
    names = ['CivTech/Libs/Database/src/DatabaseUtility_QueryCache.cpp',
             'CivTech/Libs/Database/src/Windows/DatabaseUtility_XmlSerializer.cpp',
             'CivTech/Libs/String/Common/String_Basic.cpp',
             'CivTech/Libs/Platform/Common/Platform_Memory.cpp', 'CivTech/Libs/Platform/Common/Platform_MemoryBuffer.cpp', 'CivTech/Libs/Platform/Common/Platform_String.cpp']
    libs = [run.w(str(compile_object(name))) for name in names]
    dll = next(dll for dll in link_xp2.DEPENDENCIES if dll.name == 'DatabaseDLL_FinalRelease.dll')
    shutil.copyfile(dll, build / dll.name)
    build_and_run(build, [ROOT / 'tests/Platform/WindowsDatabase.cpp'],
                  libs=[link_xp2.imports(dll, build), *libs])


def check_dll(build):
    # Exercise /MD DLL startup and the game imports independently of the
    # unfinished XP2 link. Keep the copies local to this temporary test.
    libs = []
    for dll in link_xp2.DEPENDENCIES:
        shutil.copyfile(dll, build / dll.name)
        libs.append(link_xp2.imports(dll, build))
    compile_test(build, [ROOT / 'tests/Platform/GameImports.cpp'], 'GameImports.dll',
                 flags=['/LD'], libs=libs)
    build_and_run(build, [ROOT / 'tests/Platform/LoadImports.cpp'], libs=['GameImports.lib'])


if __name__ == '__main__':
    platform = ['src/CivTech/Libs/Platform/Windows/Platform_' + name + '.cpp'
                for name in ('CriticalSection', 'GUID', 'WinGUID', 'System', 'Log')]
    cases = [
        ['tests/Platform/AlignedAllocation.cpp', 'src/CivTech/Libs/Platform/Common/Platform_Memory.cpp'],
        ['tests/Platform/Runtime.cpp', 'src/CivTech/Libs/Platform/Common/Platform_Memory.cpp', 'src/CivTech/Libs/Platform/Common/Platform_String.cpp',
         'src/CivTech/Libs/Platform/Common/Platform_StringCommon.cpp',
         'src/CivTech/Libs/String/Common/String_PlatformFunctions.cpp',
         'src/CivTech/Libs/String/Common/String_Functions.cpp',
         'src/CivTech/Libs/Platform/Windows/Platform_Time.cpp', *platform],
        ['tests/Platform/Host.cpp', *platform, 'src/CivTech/Libs/Platform/Common/Platform_JobManager.cpp',
         'src/CivTech/Libs/Platform/Common/Platform_String.cpp', 'src/CivTech/Libs/Platform/Common/Platform_Memory.cpp', 'src/CivTech/Libs/Telemetry/src/Windows/Telemetry.cpp'],
        ['tests/Platform/Streams.cpp', 'src/CivTech/Libs/Platform/Common/Platform_Memory.cpp', 'src/CivTech/Libs/Platform/Common/Platform_MemoryBuffer.cpp',
         'src/CivTech/Libs/Serialization/Common/Serialization_MemoryStreams.cpp', 'src/CivTech/Libs/Serialization/Common/Serialization_IOStreams.cpp'],
        ['tests/Platform/TempHeap.cpp', 'src/CivTech/Libs/Platform/Windows/Platform_TempHeap.cpp',
         'src/CivTech/Libs/Platform/Windows/Platform_IDebugHelper.cpp',
         'src/CivTech/Libs/Platform/Windows/Platform_System.cpp'],
        ['tests/Platform/FileIO.cpp', 'src/CivTech/Libs/Platform/Windows/Platform_IO.cpp',
         'src/CivTech/Libs/Platform/Common/Platform_Memory.cpp',
         'src/CivTech/Libs/Platform/Common/Platform_MemoryBuffer.cpp'],
        ['tests/Platform/Path.cpp', 'src/CivTech/Libs/FileSystem/Common/Path_Builder.cpp',
         'src/CivTech/Libs/Platform/Common/Platform_StringCommon.cpp'],
        ['tests/Platform/Eastl.cpp', 'src/CivTech/SDKSources/EASTL/source/allocator.cpp', 'src/CivTech/Libs/Platform/Common/Platform_String.cpp',
         *build_windows.eastl_objects()],
    ]
    for case in cases:
        with TemporaryDirectory(dir=ROOT / 'un') as temp:
            build_and_run(Path(temp), [ROOT / path for path in case])
    with TemporaryDirectory(dir=ROOT / 'un') as temp:
        check_registry(Path(temp))
    with TemporaryDirectory(dir=ROOT / 'un') as temp:
        check_dll(Path(temp))
    with TemporaryDirectory(dir=ROOT / 'un') as temp:
        check_library(Path(temp))

"""Check the Windows support code against the shipped XP2 DLL and both game hosts."""
from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path.cwd()
import build_windows
import cmp
import cmp2
import link_xp2
import winrefs
import winunits

# XP2 offsets of the host wrappers and their private cached values. Static
# names in our objects are inferred, so check each operand at its use site.
WRAPPERS = {
    '?GetLoggingOptions@Platform@': (0x991880, 0xb90668),
    '?LogEvent@Platform@': (0x9918e0, 0xb90648),
    '?CreateJobList@JobManager@': (0x992160, 0xb90698),
    '?DestroyJobSet@JobManager@': (0x992190, 0xb90678),
    '?FreeJobList@JobManager@': (0x9921d0, 0xb906a0),
    '?PushJobOntoList@JobManager@': (0x992210, 0xb90688),
    '?SpawnList@JobManager@': (0x992280, 0xb90690),
    '?Wait@JobManager@': (0x9922c0, 0xb90680),
    '?GetTempHeap@Platform@': (0x9934b0, 0xb906c0),
    '?GetDebugHelper@Platform@': (0x993510, 0xb906c8),
    '?GetSessionHash@Telemetry@': (0x9947a0, 0xb906e8),
}
OTHER = {
    '??0CriticalSection@Platform@': 0x9920e0,
    '??1CriticalSection@Platform@': 0x992100,
    '?Enter@CriticalSection@Platform@': 0x992110,
    '?Leave@CriticalSection@Platform@': 0x992120,
    '?Try@CriticalSection@Platform@': 0x992130,
    '?Allocate@TempHeap@Platform@': 0x9933e0,
    '?DeAllocate@TempHeap@Platform@': 0x993480,
    '?OwnsAllocation@TempHeap@Platform@': 0x9934e0,
    '?GetProcAddress@Platform@': 0x993550,
    '?Vsnprintf@StdC@EA@': 0x9949a0,
    '?SwitchThread@Platform@': 0x993580,
    'EXP_GetTelemetrySessionHash': 0x994960,
}


def check():
    image = cmp.locate('new')[3]
    targets = winrefs.imports(Path(cmp.DLL['new']), image)
    targets['?GetProcAddress@Platform@@YAP6AXXZPEBD@Z'] = {0x993550}
    targets['?vsnprintf@Platform@@YAHPEAD_KPEBD0@Z'] = {0x9915f0}
    wrappers = {prefix: pos for prefix, (pos, _) in WRAPPERS.items()}
    expected = {**OTHER, **wrappers}
    found = set()
    required = set()
    for unit in ('Platform_4DLLs_Platform_JobManager', 'Platform_4DLLs_Platform_System',
                 'Platform_4DLLs_Platform_CriticalSection', 'Platform_4DLLs_Platform_Log',
                 'Platform_4DLLs_Platform_TempHeap', 'Platform_4DLLs_Platform_IDebugHelper',
                 'Platform_4DLLs_Platform_String', 'Telemetry_4DLLs_Telemetry'):
        path = build_windows.BUILD / (unit + '.cpp.obj')
        literals = cmp2.lits(path)
        for name, code, relocs, _ in cmp.objfuncs(path)[1]:
            prefix = next((key for key in expected if name.startswith(key)), None)
            if not prefix:
                continue
            if prefix in found:
                raise AssertionError(f'duplicate {prefix}')
            found.add(prefix)
            if prefix == 'EXP_GetTelemetrySessionHash':
                slot, = [r[2] for r in relocs if 'atomic@' in r[2]]
                targets[slot] = {WRAPPERS['?GetSessionHash@Telemetry@'][1]}
            if prefix in WRAPPERS:
                slots = {symbol for _, _, symbol, *_ in relocs if 'atomic@' in symbol}
                slot, = slots
                targets[slot] = {WRAPPERS[prefix][1]}
                export, = [literals[s].rstrip(b'\0').decode('ascii') for _, _, s, *_ in relocs
                           if s in literals]
                required.add(export)
            issues = winrefs.check_body(image, expected[prefix], code, relocs, literals, targets)
            if issues:
                raise AssertionError((name, issues))
    if found != expected.keys() or len(required) != len(WRAPPERS):
        raise AssertionError((expected.keys() - found, required))
    for exe in ('CivilizationVI.exe', 'CivilizationVI_DX12.exe'):
        path = link_xp2.ASSETS / 'Base/Binaries/Win64Steam' / exe
        exports = subprocess.check_output(['llvm-readobj-18', '--coff-exports', path], text=True)
        missing = required - set(re.findall(r'^  Name: (\S+)$', exports, re.M))
        if missing:
            raise AssertionError((exe, missing))
    print(len(found), 'XP2 functions matched including references,', len(required),
          'host functions exported by both Windows executables')


def check_streams():
    image = cmp.locate('new')[3]
    unit, = [key for key, files in winunits.regular_units().items()
             if 'CivTech/Libs/Serialization/Common/Serialization_MemoryStreams.cpp' in files]
    path = build_windows.BUILD / (unit + '.cpp.obj')
    targets = {
        '??0MemoryBuffer@Platform@@QEAA@PEAVAllocator@1@_K@Z': {0x991940},
        '??0MemoryBuffer@Platform@@QEAA@PEAX_K@Z': {0x9919a0},
        '??0MemoryBuffer@Platform@@QEAA@XZ': {0x9919c0},
        '??1MemoryBuffer@Platform@@QEAA@XZ': {0x9919e0},
        '??_7MemoryIStream@Serialization@@6B@': {0xabfec0},
        '??_7MemoryOStream@Serialization@@6B@': {0xabff20},
        '?GrowToFit@MemoryBuffer@Platform@@QEAA_N_K@Z': {0x991b40},
        '?GrowToFit@MemoryBuffer@Platform@@QEAA_N_K0@Z': {0x991a80},
        '?Append@MemoryBuffer@Platform@@QEAAXPEBX_K@Z': {0x991a00},
        '?memcpy@Platform@@YAPEAXPEAXPEBX_K@Z': {0x990d00},
    }
    methods = {
        '??0MemoryIStream@Serialization@@QEAA@PEBX_K@Z': 0x9a9ec0,
        '??0MemoryIStream@Serialization@@QEAA@XZ': 0x9a9ef0,
        '??0MemoryOStream@Serialization@@QEAA@AEAVAllocator@Platform@@_K@Z': 0x9a9f20,
        '??0MemoryOStream@Serialization@@QEAA@XZ': 0x9a9f50,
        '?GetBytes@MemoryIStream@Serialization@@QEBAPEBEXZ': 0x956030,
        '?GetBytes@MemoryOStream@Serialization@@QEBAPEBEXZ': 0x956030,
        '?Open@MemoryIStream@Serialization@@QEAAXPEBX_K@Z': 0x9aa0c0,
    }
    # Compare overloads at their own virtual slots. Slot zero is the compiler's
    # deleting destructor. The two Write overloads and the buffer Read differ.
    known_differences = set()
    for name, slots in cmp2.vtabs(path).items():
        if name not in targets:
            continue
        base, = targets[name]
        for offset, method in slots[1:]:
            address, = struct.unpack_from('<Q', image, base + offset)
            methods[method] = address - 0x180000000
            if method.startswith('?Write@') or (method.startswith('?Read@') and 'AEAVMemoryBuffer@' in method):
                known_differences.add(method)
    bodies = {n: (c, r) for n, c, r, _ in cmp.objfuncs(path)[1]}
    matched = 0
    for name, address in methods.items():
        code, relocs = bodies[name]
        issues = winrefs.check_body(image, address, code, relocs, {}, targets)
        if not issues:
            matched += 1
        elif name not in known_differences:
            raise AssertionError((name, issues))
    if len(methods) != 24 or matched < 21:
        raise AssertionError((len(methods), matched))
    print(matched, 'of', len(methods), 'XP2 memory stream methods matched including references')


def check_climate_callbacks():
    image = cmp.locate('new')[3]
    path = build_windows.BUILD / 'Cache_Game_Climate_EventStream.cpp.obj'
    functions = cmp.objfuncs(path)[1]
    manager = '@Manager@EventStream@Climate@Game@Cache@GameCore@@'
    dispatch, = [n for n, *_ in functions if n.startswith('?Add' + manager)]
    expected = {'OnClimateEvent': 0x8cdb0, 'OnOneOff': 0x8ce90, 'OnResourceConsumedToMap': 0x8cef0}
    for method, address in expected.items():
        (code, relocs), = [(code, relocs) for name, code, relocs, _ in functions
                           if name.startswith('?' + method + manager)]
        if [r[2] for r in relocs] != [dispatch] or not code.endswith(b'\xc3'):
            raise AssertionError(f'{method} should call the shared climate dispatcher')
        issues = winrefs.check_body(image, address, code, relocs, {}, {dispatch: {0x8b930}})
        if issues:
            raise AssertionError((method, issues))
    print(len(expected), 'climate callbacks matched including the dispatch target')


if __name__ == '__main__':
    check()
    check_streams()
    check_climate_callbacks()

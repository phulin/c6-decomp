"""Replay the XP2 objects for the twelve reviewed methods and their event handlers."""
from pathlib import Path
import struct
import cmp
import cmp2
import winregistrations
from winreplay import bind

SUMMARY = 'GameCore/GameSummary/GeneralPlayerDataProvider'
JSON = 'Host/Windows/Data/VariantContainers'
LUA = 'Host/Windows/Lua/TypedVariants'
CONTEXT = 'Host/Windows/Exports/Context'
METHODS = {
    0x58fc60: (CONTEXT, '?Create@Context@Exports@'),
    0x626a90: (SUMMARY, '?ProvideData@GeneralPlayerDataProvider@'),
    0x626b30: (SUMMARY, '?Initialize@GeneralPlayerDataProvider@'),
    0x6286f0: (SUMMARY, '?ProvideGameData@GeneralPlayerDataProvider@'),
    0x9a84e0: (JSON, '?WriteTypedVariantMap@'),
    0x9a8560: (JSON, '?WriteTypedVariantVector@'),
    0x9a86b0: (JSON, 'ReadTypedVariantMap'),
    0x9a86c0: (JSON, 'ReadTypedVariantVector'),
    0x9a89d0: (JSON, 'ReadIntoNewTypedVariantMap'),
    0x9a8a60: (JSON, 'ReadIntoNewTypedVariantVector'),
    0x9a9480: (JSON, '?ToJSON@VariantJSON@'),
    0x9af980: (LUA, '?ToArray@Details@Lua@'),
}

# Handler types and destinations, in subscription order. Check each _Do_call
# against the function pointer stored in slot 2 of its XP2 table.
HANDLERS = [
    ('BuildingConstructed', 0x627aa0), ('CityBuilt', 0x627bb0),
    ('CityConquered', 0x627c60), ('CityLiberated', 0x627d30),
    ('CityRazed', 0x627db0), ('CombatOccurred', 0x627e30),
    ('DistrictConstructed', 0x6281b0), ('FindWonder', 0x628290),
    ('GreatPersonCreated', 0x628300), ('NuclearWeaponDetonated', 0x628380),
    ('PlayerTriggerGoodyHut', 0x628400), ('ReligionFounded', 0x628470),
    ('UnitCreated', 0x628560), ('PlayerTriggerGoodyHut', 0x628400),
    ('WarDeclared', 0x628610),
]

# Addresses of the independently identified globals, imports, constructors,
# signal operations, conversions and Lua API routines in the 2024 image.
TARGETS = {
    '?s_hHeap@Exports@': 0xb676a0, '__imp_HeapCreate': 0x9b7240,
    '__imp_HeapSetInformation': 0x9b7260, '__imp_HeapAlloc': 0x9b7250,
    '??0Context@Exports@': 0x58fb40, '?ms_vInstances@Exports@': 0xb8f0c0,
    '?DoInsertValue@?$vector@PEAVContext@Exports@': 0x13870,
    '?ms_pkCurrentGame@Globals@Context@': 0xb8aa68,
    '?ProvideGameData@GeneralPlayerDataProvider@': 0x6286f0,
    '?IsValidPlayer@TurnDataProvider@GameSummary@GameCore@@IEBA_NAEBVInstance@Player@': 0x5e4f20,
    '?GetCurrentGameTurn@TurnDataProvider@': 0x5e4da0,
    '?CollectPlayerTurnData@GeneralPlayerDataProvider@': 0x627460,
    '?CollectGameTurnData@GeneralPlayerDataProvider@': 0x627340,
    '?GetGameSummary@TurnDataProvider@': 0x956030,
    '?GetGovernmentDefinitions@Definitions@': 0x7d0be0,
    '?GetUnitDefinitions@Definitions@': 0x7d1b00,
    '?AddRulesetType@Repository@GameSummary@': 0x5e88c0,
    '?EnsureRing@?$ProtoSignal@': 0x620660,
    '?AddBefore@SignalLink@?$ProtoSignal@': 0x2208e0,
    '??0Handle@Message@': 0x602990, '??1Handle@Message@': 0x6029a0,
    '?Track@TurnDataProvider@': 0x5e5190,
    '?GetMemBlockType@Platform@': 0x393620,
    '??2@YAPEAX_KHPEBDHHH@Z': 0x990900, '??0TypedVariantMap@': 0x99e4b0,
    '??0TypedVariantVector@': 0x9a7740, '?Reallocate@Pool@': 0x70cbe0,
    '?begin@Table@Lua@': 0x9aecc0, '?end@Table@Lua@': 0x9aee30,
    '??8iterator@Table@Lua@': 0x9ae420, '??1Value@Lua@': 0x9ae1b0,
    '?LockAccess@Details@Lua@': 0x9adf70, '?UnlockAccess@Details@Lua@': 0x9ae060,
    '?Push@Value@Lua@': 0x9aea10, '?Advance@iterator@Table@Lua@': 0x9ae490,
    '?hksi_lua_tonumber@': 0x22280, '?hksi_lua_toboolean@': 0x15950,
    '?hksi_lua_tostring@': 0x15670,
    '?CreateVariantVector@TypedVariantManager@': 0x99dfe0,
    '?AddVariant@TypedVariantVector@Data@@QEAAPEAVTypedVariant@2@PEBD@Z': 0x9a7970,
}


def source_path(obj):
    if obj == SUMMARY:
        return 'src/Civ6/Src/GameCore/Shared/Base/GameSummary_BaseSharedDataProviders.cpp'
    return 'src/' + obj + '.cpp'


def resolve(name):
    if name.startswith('?CreateVariant@TypedVariantManager@'):
        return {'PEBII@Z': 0x99da30, 'PEBMI@Z': 0x99dad0, 'PEB_NI@Z': 0x99db70}[name.split('@')[-2]+'@Z']
    if name.startswith('?ToJSON@VariantJSON@'):
        kind = name.split('AEBV')[1].split('@')[0]
        return {'TypedVariant': 0x9a8f30, 'TypedVariantMap': 0x9a9120, 'TypedVariantVector': 0x9a9480}[kind]
    if name.startswith('?FromJSON@VariantJSON@'):
        return {'TypedVariantMap': 0x9a8d50, 'TypedVariantVector': 0x9a8e50}[name.split('AEAV')[1].split('@')[0]]
    target, = [a for key, a in TARGETS.items() if name.startswith(key)]
    return target


def check(symbols=None):
    image, _, _ = winregistrations.pd.load(cmp.DLL['new'])
    paths = {src: Path('obj6') / (src.replace('/', '_') + '.cpp.obj') for src, _ in METHODS.values()}
    objects = {src: {n: (code, rs) for n, code, rs, _ in cmp.objfuncs(path)[1]} for src, path in paths.items()}
    tables = cmp2.vtabs(paths[SUMMARY])
    literals = cmp2.lits(paths[SUMMARY])
    fixed = {}
    callbacks = {}
    for name, (_, rs) in objects[JSON].items():
        if not name.startswith('??R<lambda_'):
            continue
        ctor, = [s for _, _, s, *_ in rs if s.startswith('??0TypedVariant')]
        kind = ctor[3:].split('@')[0]
        wrapper, = [n for n, (_, refs) in objects[JSON].items()
                    if n.startswith('?<lambda_invoker_cdecl>') and any(s == name for _, _, s, *_ in refs)]
        callbacks['ReadIntoNew'+kind] = name
        callbacks['Read'+kind] = wrapper
        fixed[name] = {'TypedVariantMap': 0x9a89d0, 'TypedVariantVector': 0x9a8a60}[kind]
    assert len(callbacks) == 4
    targets = {
        'KIND_GOVERNMENT': 0xa20f30, 'KIND_UNIT': 0xa20f40,
    }
    for text, a in targets.items():
        value = text.encode() + b'\0'
        assert image.startswith(value, a)
        key, = [n for n, data in literals.items() if data == value]
        fixed[key] = a
    assert struct.unpack_from('<d', image, 0x9bd5c0)[0] == 2147483647.0
    fixed['__real@41dfffffffc00000'] = 0x9bd5c0
    source = image[0xabfbe0:image.index(b'\0', 0xabfbe0)]
    assert source.endswith(b'Data_Variant_JSONSerialization.cpp') and source in paths[JSON].read_bytes()
    # Follow the registered std::function table to its real handler before
    # using that table address in the initializer comparison.
    init, = [rs for n, (_, rs) in objects[SUMMARY].items() if n.startswith(METHODS[0x626b30][1])]
    refs = [n for _, _, n, *_ in init if n.startswith('??_7?$_Func_impl@')]
    assert len(set(refs)) == len(refs) == len(HANDLERS)
    for i, (table, (event, dest)) in enumerate(zip(refs, HANDLERS)):
        addr = 0xa210d0 + 48*i
        body = struct.unpack_from('<Q', image, addr+16)[0] - 0x180000000
        code, rs = objects[SUMMARY][dict(tables[table])[16]]
        ref, = [n for _, _, n, *_ in rs]
        assert ref.startswith('?On'+event+'@GeneralPlayerDataProvider@')
        assert bind(code, rs, body, None, {ref: dest}) == image[body:body+len(code)], event
        fixed[table] = addr
    sizes = {}
    for a, (src, key) in METHODS.items():
        name, = [n for n in objects[src] if n.startswith(callbacks.get(key, key))]
        code, rs = objects[src][name]
        for _, _, target, *_ in rs:
            if target.startswith('?source@?A0x'):
                fixed[target] = 0xabfbe0
            if target not in fixed:
                fixed[target] = resolve(target)
        actual = bind(code, rs, a, None, fixed)
        assert actual == image[a:a+len(code)], (hex(a), name)
        assert image[a+len(code)] == 0xcc or (a+len(code)) % 16 == 0
        sizes[a] = (len(code), len(rs))
        if symbols is not None:
            symbols[a] = name
    assert (len(sizes), sum(x for x,y in sizes.values()), sum(y for x,y in sizes.values())) == (12, 4516, 183)
    print('Checked', len(sizes), 'reviewed methods,', sum(x for x,y in sizes.values()),
          'bytes including', sum(y for x,y in sizes.values()), 'address fields and 15 event handlers.')
    return sizes


def check_helpers():
    image, _, _ = winregistrations.pd.load(cmp.DLL['new'])
    manager = 'Host_Windows_Data_TypedVariantManager'
    extra = {
        0x5e5190: ('GameCore_GameSummary_TurnDataProvider', '?Track@TurnDataProvider@'),
        0x627e30: (SUMMARY.replace('/', '_'), '?OnCombatOccurred@GeneralPlayerDataProvider@'),
        0x99da30: (manager, 'PEBII@Z'),
        0x99dad0: (manager, 'PEBMI@Z'),
        0x99db70: (manager, 'PEB_NI@Z'),
    }
    targets = {
        '?push_back@?$vector@VHandle@Message@': 0x24f250,
        '?memcpy@Platform@': 0x990d00,
        '?IsValidPlayer@TurnDataProvider@GameSummary@GameCore@@IEBA_NW4PlayerTypes': 0x5e4fc0,
        '?GetPlayerObjectId@Instance@GameSummary@': 0x249760,
        '?AdjustDataSetValue@Repository@': 0x5e8b00,
        '?GetMaxDamage@Instance@Unit@': 0x3a39a0,
        '?GetOrCreateDataPoint@Repository@': 0x5e9670,
        '?AdjustValue@DataPoint@': 0x5e8b40,
    }
    pool = cmp2.lits('obj6/' + SUMMARY.replace('/', '_') + '.cpp.obj')
    strings = {0xa20fd0: 'Combats', 0xa20fd8: 'UnitsLostByType', 0x9d6148: 'UnitsLost',
               0xa20fe8: 'UnitsKilled', 0xa20ff8: 'UnitsKilledByType'}
    fixed = {}
    for a, text in strings.items():
        value = text.encode() + b'\0'
        assert image.startswith(value, a)
        key, = [n for n, data in pool.items() if data == value]
        fixed[key] = a
    seen = {}
    for a, (obj, key) in extra.items():
        rows = cmp.objfuncs('obj6/' + obj + '.cpp.obj')[1]
        (name, code, rs, _), = [row for row in rows if
            (row[0].startswith('?CreateVariant@TypedVariantManager@') and row[0].endswith(key)
             if obj == manager else row[0].startswith(key))]
        for _, _, symbol, *_ in rs:
            if symbol in fixed:
                continue
            hits = [v for k,v in targets.items() if symbol.startswith(k)]
            fixed[symbol] = hits[0] if len(hits) == 1 else resolve(symbol)
        assert bind(code, rs, a, None, fixed) == image[a:a+len(code)], name
        seen[a] = (len(code), len(rs))
    print('Checked five additional helpers,', sum(x for x,y in seen.values()), 'bytes.')
    return seen


def context_methods(image, funcs, literals):
    """Verify the XP2 context lifetime functions and their shared heap."""
    import winrefs

    imports = winrefs.imports(Path(cmp.DLL['new']),image)
    methods = {
        '??0Context@Exports@GameCore@@IEAA@XZ': 0x58fb40,
        '?Allocate@Context@Exports@GameCore@@SAPEAX_K@Z': 0x58fbc0,
        '?Create@Context@Exports@GameCore@@SAPEAV123@XZ': 0x58fc60,
        '?Destroy@Context@Exports@GameCore@@SAXPEAV123@@Z': 0x58fd10,
        '?DestroyAll@Context@Exports@GameCore@@SAXXZ': 0x58fe00,
        '?Free@Context@Exports@GameCore@@SAXPEAX@Z': 0x58ff80,
    }
    anchors = {
        '??_7Context@Exports@': 0xa101e8,
        '??0Instance@Context@XP2@': 0x7503e0,
        '?IsInitialized@Instance@Context@': 0x46290,
    }
    targets = {}
    for n,a in methods.items():
        ((code,rs),obj), = funcs[n].items()
        for _,_,dep,_,_ in rs:
            if dep in literals[obj]:
                value = literals[obj][dep]
                if not value.endswith(b'Export_Context.cpp\0') or not image.startswith(value,0xa10470):
                    raise ValueError('unexpected allocation site in Context')
                targets[dep] = 0xa10470
            elif dep.startswith('__imp_'):
                targets[dep], = imports[dep]
            elif dep.startswith(tuple(anchors)):
                targets[dep], = [v for k,v in anchors.items() if dep.startswith(k)]
            else:
                targets[dep] = resolve(dep)
        if bind(code,rs,a,None,targets) != image[a:a+len(code)]:
            raise ValueError(f'XP2 context mismatch at {a:#x}')
    return methods,targets

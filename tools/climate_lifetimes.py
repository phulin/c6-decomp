"""Check the XP2 climate and lowland lifetime variants against DWARF and GNU objdump."""
import json

from class_assembly import read_tsv
from inventory import ROOT, require
from special_members import Native


def verify(native):
    climate = 'GameCore::Game::Climate::'
    terrain = 'GameCore::Map::Terrain::'
    models = ['SeaLevelModel', 'AtmosphereModel', 'ResourceModel', 'StormModel', 'DroughtModel', 'OneOffModel']
    owners = {climate + name for name in models + ['ClimateDataModel', 'ClimateDataHandler']}
    owners.update({terrain + 'CoastalLowlandDataModel', terrain + 'CoastalLowlandDataHandler',
                   terrain + 'Manager'})
    classes = {}
    methods = {}
    with (native.folder / 'types.jsonl').open() as stream:
        for line in stream:
            if 'Climate::' not in line and 'Map::Terrain::' not in line:
                continue
            row = json.loads(line)
            if row['name'] not in owners:
                continue
            classes[row['name']] = [base['decl'] for base in row['bases']]
            if row['name'] == terrain + 'Manager':
                require(classes[row['name']] == ['public GameCore::Map::Component::IInstance'],
                        'terrain component base changed')
                require([(m['offset'], m['name']) for m in row['members'] if 'offset' in m] == [
                    (0x18, 'm_syncArchive'), (0xb0, 'm_kCoastalLowlandData'), (0x108, 'm_aDeserts'),
                    (0x138, 'm_aMountainRanges'), (0x168, 'm_aNamedLakes'), (0x198, 'm_aNamedOceans'),
                    (0x1c8, 'm_aNamedSeas')], 'terrain archive field order changed')
            for member in row['members']:
                if member['name'].lstrip('~') != row['short_name']:
                    continue
                for entry in member.get('definitions', ()):
                    address = hex(entry['rva'])
                    require(entry['linkage'] in {symbol for symbol, _ in native.raw[address]}, address)
                    methods[address] = (row['name'], member.get('artificial', False), entry['linkage'])
    require(classes[climate + 'ClimateDataModel'] == ['public virtual ' + climate + name for name in models],
            'climate model base order changed')
    require(classes[climate + 'ClimateDataHandler'] == ['public ' + climate + 'ClimateDataModel'] and
            classes[terrain + 'CoastalLowlandDataHandler'] == ['public ' + terrain + 'CoastalLowlandDataModel'],
            'handler inheritance changed')

    def lifetime(address, name, variant):
        owner, artificial, linkage = methods[address]
        require(owner == name and artificial == variant.startswith('D') and variant + 'E' in linkage,
                f'{address}: unexpected DWARF lifetime')
        return native.body(address)

    constructors, destructors = [], []
    source = (ROOT / 'src/GameCore/Game/Climate/Manager.cpp').read_text()
    for i, name in enumerate(models):
        require(classes[climate + name] == ['protected virtual ' + climate + 'ClimateData'], name)
        ctor, dtor = hex(0x2730cd0 + 16 * i), hex(0x2730de0 - 16 * i)
        constructors.append(ctor)
        destructors.insert(0, dtor)
        require(lifetime(ctor, climate + name, 'C2') ==
                ('mov rax,QWORD PTR [rsi]', 'mov QWORD PTR [rdi],rax', 'ret'), ctor)
        require(lifetime(dtor, climate + name, 'D2') == ('ret',), dtor)
        for address, method in [(ctor, name), (dtor, '~' + name)]:
            require(f'// Linux XP2 RVA {address}\n{name}::{method}() = default;' in source, address)

    model = climate + 'ClimateDataModel'
    setup = lifetime('0x2730d30', model, 'C2')
    require(setup == lifetime('0x2975250', model, 'C2') and len(setup) == 26 and setup[-1] == 'ret'
            and all(ins.startswith('mov ') for ins in setup[:-1]), 'different VTT setup')
    require(lifetime('0x273a880', model, 'D2') == ('ret',), 'model base destruction')
    for address, variant in [('0x2974190', 'C1'), ('0x2974280', 'D1'), ('0x29752b0', 'D2')]:
        lifetime(address, climate + 'ClimateDataHandler', variant)
    for address, variant in [('0x2dedbd0', 'C2'), ('0x2dedcd0', 'C2'), ('0x2817900', 'D2')]:
        lifetime(address, terrain + 'CoastalLowlandDataModel', variant)
    lifetime('0x2df22f0', terrain + 'CoastalLowlandDataHandler', 'C2')

    for address, variant in [('0x2defea0', 'C2'), ('0x2df3290', 'D2'), ('0x2df3300', 'D0')]:
        lifetime(address, terrain + 'Manager', variant)
    require('m_kCoastalLowlandData' not in source and 'terrain_archive' not in source,
            'climate must borrow terrain')

    # Distinguish the cache default constructor from the archive overload in the game.
    expected = {
        '0x2730b30': ['0x2967940', *constructors, '0x2730d30'],
        '0x2974190': ['0x2967940', *constructors, '0x2975250'],
        '0x2974280': ['0x29752b0', *destructors, '0x2730df0'],
        '0x29752b0': ['0x273a880'],
        '0x2817210': ['0x2dedbd0'],
        '0x2df22f0': ['0x2dedcd0'],
        '0x2dedbd0': ['0x2a177e0', '0x2df1e20', '0x2dedc20', '0x2817920', '0x2817980'],
        '0x2dedcd0': ['0x2a177e0', '0x1fe2b40', '0x2df1e70', '0x1fcc250', '0x2dedc20',
                      '0x2817920', '0x1fcc250', '0x2817980'],
        '0x2817900': ['0x2817920', '0x2817980'],
        '0x2dedb50': ['0x2defea0'],
        '0x2defea0': ['0x2a42660', '0x1fe2b40', '0x2824770', '0x2df22d0', '0x1fcc250', '0x2df22f0',
                      '0x1fe2b40', '0x2df2300', '0x1fcc250', '0x1fe2b40', '0x2df2350', '0x1fcc250',
                      *(['0x1fe2b40', '0x2df23a0', '0x1fcc250'] * 3),
                      '0x1fcc250', '0x2df23f0', '0x1fcc250', '0x2df23f0', '0x1fcc250', '0x2df2450',
                      '0x2df24b0', '0x2817900', '0x2a42680', '0x1fcc250', '0x1fcc250', '0x1fcc250'],
        '0x2df0120': ['0x2df2510', '0x2df2550', '0x2df2570', '0x2df25b0',
                      *(['0x2df25d0', '0x2df2610'] * 3)],
        '0x2df3290': ['0x2df23f0', '0x2df23f0', '0x2df23f0', '0x2df2450', '0x2df24b0',
                      '0x2817900', '_ZN12FAutoArchiveD2Ev', '0x2a42680'],
        '0x2df3300': ['0x2df3290', '_ZdlPv'],
    }
    calls = {addr: [] for addr in expected}
    for row in read_tsv(native.folder.parent / 'graph/direct.tsv'):
        address = row['source']
        if address in calls and (row['target'] or address in ('0x2df3290', '0x2df3300')):
            calls[address].append(row['target'] or row['external'])
    require(calls == expected, 'native construction, unwind or teardown order changed')
    print(f'{len(methods)} native lifetime addresses, {len(classes)} DWARF owners, {len(calls)} caller sequences verified.')


if __name__ == '__main__':
    verify(Native())

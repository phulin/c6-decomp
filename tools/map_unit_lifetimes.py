"""Check the map component vector's implicit members against XP2 DWARF and GNU objdump."""
import json

from inventory import require
from special_members import Native


def verify():
    native = Native()
    owner = 'GameCore::Map::ComponentIDFixedVector'
    with (native.folder / 'types.jsonl').open() as types:
        row, = (json.loads(line) for line in types if f'"name":"{owner}","namespace"' in line)
    base, = row['bases']
    require(row['size'] == 104 and base['offset'] == 0 and base['access'] == 'public' and
            base['name'] == 'Types::InlineVector<GameCore::Player::ComponentID, DEFAULT_INFO_ARRAY_SIZE, true, Platform::c_eMPoolGameCore>' and
            all(m['kind'] == 'method' for m in row['members']), 'unexpected map component vector layout')

    vector = ('Types::Vector<GameCore::Player::ComponentID, '
              'Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >')
    expected = {
        '0x2a4eec0': (f'jmp 1f6c0b0 <{vector}::Vector()@plt>',),
        '0x24272d0': (f'jmp 1e1d570 <{vector}::Vector({vector} const&)@plt>',),
        '0x27c4560': ('push rbx', 'mov rbx,rdi', f'call 1eba0d0 <{vector}::operator=({vector} const&)@plt>',
                      'mov rax,rbx', 'pop rbx', 'ret'),
    }
    artificial = {hex(m['rva']): m['linkage'] for m in row['members'] if m.get('artificial')}
    require(expected.keys() == artificial.keys(), 'unexpected artificial map component vector members')
    for address, body in expected.items():
        require(any(name == artificial[address] for name, _ in native.raw[address]), f'{address}: wrong linkage')
        require(native.body(address) == body, f'{address}: unexpected work beyond base member forwarding')
    print('Verified three implicit map component vector members')


if __name__ == '__main__':
    verify()

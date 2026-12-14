#include "xp2/GameCore/WorldBuilder/Player/Remapping/RemapList.hpp"

namespace xp2::GameCore::WorldBuilder::Player::Remapping {

// XP2 pending 0x2d6eaf0
bool RemapList::Add(const GameCore::WorldBuilder::Player::Remapping::Entry & kEntry) {
    /* XP2 assembly
    0x2d6eaf0: push   r14
    0x2d6eaf2: push   rbx
    0x2d6eaf3: push   rax
    0x2d6eaf4: mov    r14,rsi
    0x2d6eaf7: mov    rbx,rdi
    0x2d6eafa: mov    esi,DWORD PTR [r14]
    0x2d6eafd: call   1f76240 <GameCore::WorldBuilder::Player::Remapping::RemapList::RemoveTarget(GameCore::PlayerTypes)@plt>
    0x2d6eb02: mov    esi,DWORD PTR [r14+0x4]
    0x2d6eb06: mov    rdi,rbx
    0x2d6eb09: call   1e920c0 <GameCore::WorldBuilder::Player::Remapping::RemapList::RemoveSource(unsigned int)@plt>
    0x2d6eb0e: mov    rdi,rbx
    0x2d6eb11: mov    rsi,r14
    0x2d6eb14: call   1f41260 <std::__1::list<GameCore::WorldBuilder::Player::Remapping::Entry, std::__1::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >::push_back(GameCore::WorldBuilder::Player::Remapping::Entry const&)@plt>
    0x2d6eb19: mov    al,0x1
    0x2d6eb1b: add    rsp,0x8
    0x2d6eb1f: pop    rbx
    0x2d6eb20: pop    r14
    0x2d6eb22: ret
    */
    xp2::unimplemented(0x2d6eaf0);
}

// XP2 pending 0x2d6eb30
void RemapList::RemoveTarget(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6eb30: mov    eax,esi
    0x2d6eb32: mov    rsi,QWORD PTR [rdi+0x8]
    0x2d6eb36: cmp    rdi,rsi
    0x2d6eb39: jne    2d6eb49
    0x2d6eb3b: ret
    0x2d6eb3c: nop    DWORD PTR [rax+0x0]
    0x2d6eb40: mov    rsi,QWORD PTR [rsi+0x8]
    0x2d6eb44: cmp    rdi,rsi
    0x2d6eb47: je     2d6eb3b
    0x2d6eb49: cmp    DWORD PTR [rsi+0x10],eax
    0x2d6eb4c: jne    2d6eb40
    0x2d6eb4e: jmp    1ef7820 <std::__1::list<GameCore::WorldBuilder::Player::Remapping::Entry, std::__1::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >::erase(std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*>)@plt>
    */
    xp2::unimplemented(0x2d6eb30);
}

// XP2 pending 0x2d6eb60
void RemapList::RemoveSource(unsigned int uiWBPlayerID) {
    /* XP2 assembly
    0x2d6eb60: mov    eax,esi
    0x2d6eb62: mov    rsi,QWORD PTR [rdi+0x8]
    0x2d6eb66: cmp    rdi,rsi
    0x2d6eb69: jne    2d6eb79
    0x2d6eb6b: ret
    0x2d6eb6c: nop    DWORD PTR [rax+0x0]
    0x2d6eb70: mov    rsi,QWORD PTR [rsi+0x8]
    0x2d6eb74: cmp    rdi,rsi
    0x2d6eb77: je     2d6eb6b
    0x2d6eb79: cmp    DWORD PTR [rsi+0x14],eax
    0x2d6eb7c: jne    2d6eb70
    0x2d6eb7e: jmp    1ef7820 <std::__1::list<GameCore::WorldBuilder::Player::Remapping::Entry, std::__1::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >::erase(std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*>)@plt>
    */
    xp2::unimplemented(0x2d6eb60);
}

// XP2 pending 0x2d6eb90
const GameCore::WorldBuilder::Player::Remapping::Entry * RemapList::FindTarget(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2d6eb90: mov    rcx,QWORD PTR [rdi+0x8]
    0x2d6eb94: xor    eax,eax
    0x2d6eb96: cmp    rdi,rcx
    0x2d6eb99: jne    2d6eba9
    0x2d6eb9b: ret
    0x2d6eb9c: nop    DWORD PTR [rax+0x0]
    0x2d6eba0: mov    rcx,QWORD PTR [rcx+0x8]
    0x2d6eba4: cmp    rdi,rcx
    0x2d6eba7: je     2d6eb9b
    0x2d6eba9: cmp    DWORD PTR [rcx+0x10],esi
    0x2d6ebac: jne    2d6eba0
    0x2d6ebae: add    rcx,0x10
    0x2d6ebb2: mov    rax,rcx
    0x2d6ebb5: ret
    */
    xp2::unimplemented(0x2d6eb90);
}

// XP2 pending 0x2d6ebc0
const GameCore::WorldBuilder::Player::Remapping::Entry * RemapList::FindSource(unsigned int uiWBPlayerID) const {
    /* XP2 assembly
    0x2d6ebc0: mov    rcx,QWORD PTR [rdi+0x8]
    0x2d6ebc4: xor    eax,eax
    0x2d6ebc6: cmp    rdi,rcx
    0x2d6ebc9: jne    2d6ebd9
    0x2d6ebcb: ret
    0x2d6ebcc: nop    DWORD PTR [rax+0x0]
    0x2d6ebd0: mov    rcx,QWORD PTR [rcx+0x8]
    0x2d6ebd4: cmp    rdi,rcx
    0x2d6ebd7: je     2d6ebcb
    0x2d6ebd9: cmp    DWORD PTR [rcx+0x14],esi
    0x2d6ebdc: jne    2d6ebd0
    0x2d6ebde: add    rcx,0x10
    0x2d6ebe2: mov    rax,rcx
    0x2d6ebe5: ret
    */
    xp2::unimplemented(0x2d6ebc0);
}

// XP2 pending 0x2d6eea0
RemapList::RemapList() {
    /* XP2 assembly
    0x2d6eea0: mov    QWORD PTR [rdi],rdi
    0x2d6eea3: mov    QWORD PTR [rdi+0x8],rdi
    0x2d6eea7: mov    QWORD PTR [rdi+0x10],0x0
    0x2d6eeaf: ret
    */
    xp2::unimplemented(0x2d6eea0);
}

// XP2 pending 0x2d6ef60
GameCore::WorldBuilder::Player::Remapping::RemapList & RemapList::operator=(const GameCore::WorldBuilder::Player::Remapping::RemapList &) {
    /* XP2 assembly
    0x2d6ef60: push   rbx
    0x2d6ef61: mov    rax,rsi
    0x2d6ef64: mov    rbx,rdi
    0x2d6ef67: cmp    rbx,rax
    0x2d6ef6a: je     2d6ef7d
    0x2d6ef6c: mov    rsi,QWORD PTR [rax+0x8]
    0x2d6ef70: xor    ecx,ecx
    0x2d6ef72: mov    rdi,rbx
    0x2d6ef75: mov    rdx,rax
    0x2d6ef78: call   1e80180 <void std::__1::list<GameCore::WorldBuilder::Player::Remapping::Entry, std::__1::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >::assign<std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*> >(std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*>, std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*>, std::__1::enable_if<__is_input_iterator<std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*> >::value, void>::type*)@plt>
    0x2d6ef7d: mov    rax,rbx
    0x2d6ef80: pop    rbx
    0x2d6ef81: ret
    */
    xp2::unimplemented(0x2d6ef60);
}

} // namespace xp2::GameCore::WorldBuilder::Player::Remapping

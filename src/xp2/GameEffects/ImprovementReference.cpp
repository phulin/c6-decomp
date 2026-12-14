#include "xp2/GameEffects/ImprovementReference.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x23de010
ImprovementReference::ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x23de010: push   rbp
    0x23de011: push   r15
    0x23de013: push   r14
    0x23de015: push   rbx
    0x23de016: push   rax
    0x23de017: mov    r15d,r8d
    0x23de01a: mov    ebp,ecx
    0x23de01c: mov    r14,rdx
    0x23de01f: mov    rbx,rdi
    0x23de022: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x23de027: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x23de02e: mov    DWORD PTR [rbx+0xc],ebp
    0x23de031: mov    DWORD PTR [rbx+0x10],r15d
    0x23de035: test   r14,r14
    0x23de038: je     23de045
    0x23de03a: mov    rdi,r14
    0x23de03d: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x23de042: mov    DWORD PTR [rbx+0x8],eax
    0x23de045: add    rsp,0x8
    0x23de049: pop    rbx
    0x23de04a: pop    r14
    0x23de04c: pop    r15
    0x23de04e: pop    rbp
    0x23de04f: ret
    */
    xp2::unimplemented(0x23de010);
}

// XP2 pending 0x23de0a0
bool ImprovementReference::operator<(const GameEffects::ImprovementReference & other) const {
    /* XP2 assembly
    0x23de0a0: push   r15
    0x23de0a2: push   r14
    0x23de0a4: push   rbx
    0x23de0a5: sub    rsp,0x30
    0x23de0a9: mov    r14,rsi
    0x23de0ac: mov    rbx,rdi
    0x23de0af: mov    eax,DWORD PTR [rbx+0x8]
    0x23de0b2: mov    DWORD PTR [rsp+0x18],eax
    0x23de0b6: mov    eax,DWORD PTR [rbx+0xc]
    0x23de0b9: mov    DWORD PTR [rsp+0x1c],eax
    0x23de0bd: lea    rdi,[rsp+0x20]
    0x23de0c2: mov    rsi,rbx
    0x23de0c5: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x23de0ca: mov    eax,DWORD PTR [rbx+0x10]
    0x23de0cd: mov    DWORD PTR [rsp+0x28],eax
    0x23de0d1: mov    eax,DWORD PTR [r14+0x8]
    0x23de0d5: mov    DWORD PTR [rsp],eax
    0x23de0d8: mov    eax,DWORD PTR [r14+0xc]
    0x23de0dc: mov    DWORD PTR [rsp+0x4],eax
    0x23de0e0: lea    rdi,[rsp+0x8]
    0x23de0e5: mov    rsi,r14
    0x23de0e8: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x23de0ed: mov    eax,DWORD PTR [r14+0x10]
    0x23de0f1: mov    DWORD PTR [rsp+0x10],eax
    0x23de0f5: mov    eax,DWORD PTR [rsp+0x18]
    0x23de0f9: mov    ecx,DWORD PTR [rsp]
    0x23de0fc: mov    bl,0x1
    0x23de0fe: cmp    eax,ecx
    0x23de100: jl     23de140
    0x23de102: cmp    ecx,eax
    0x23de104: jl     23de13e
    0x23de106: mov    eax,DWORD PTR [rsp+0x1c]
    0x23de10a: mov    ecx,DWORD PTR [rsp+0x4]
    0x23de10e: cmp    eax,ecx
    0x23de110: jl     23de140
    0x23de112: cmp    ecx,eax
    0x23de114: jl     23de13e
    0x23de116: lea    r14,[rsp+0x20]
    0x23de11b: lea    r15,[rsp+0x8]
    0x23de120: mov    rdi,r14
    0x23de123: mov    rsi,r15
    0x23de126: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23de12b: test   al,al
    0x23de12d: jne    23de140
    0x23de12f: mov    rdi,r15
    0x23de132: mov    rsi,r14
    0x23de135: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23de13a: test   al,al
    0x23de13c: je     23de14c
    0x23de13e: xor    ebx,ebx
    0x23de140: mov    eax,ebx
    0x23de142: add    rsp,0x30
    0x23de146: pop    rbx
    0x23de147: pop    r14
    0x23de149: pop    r15
    0x23de14b: ret
    0x23de14c: mov    eax,DWORD PTR [rsp+0x28]
    0x23de150: cmp    eax,DWORD PTR [rsp+0x10]
    0x23de154: setl   bl
    0x23de157: jmp    23de140
    */
    xp2::unimplemented(0x23de0a0);
}

// XP2 pending 0x242fe30
ImprovementReference::ImprovementReference(const GameEffects::ImprovementReference &) {
    /* XP2 assembly
    0x242fe30: push   r14
    0x242fe32: push   rbx
    0x242fe33: push   rax
    0x242fe34: mov    rbx,rsi
    0x242fe37: mov    r14,rdi
    0x242fe3a: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x242fe3f: mov    eax,DWORD PTR [rbx+0x10]
    0x242fe42: mov    DWORD PTR [r14+0x10],eax
    0x242fe46: mov    rax,QWORD PTR [rbx+0x8]
    0x242fe4a: mov    QWORD PTR [r14+0x8],rax
    0x242fe4e: add    rsp,0x8
    0x242fe52: pop    rbx
    0x242fe53: pop    r14
    0x242fe55: ret
    */
    xp2::unimplemented(0x242fe30);
}

} // namespace xp2::GameEffects

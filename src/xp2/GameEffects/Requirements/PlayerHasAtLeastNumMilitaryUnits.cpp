#include "xp2/GameEffects/Requirements/PlayerHasAtLeastNumMilitaryUnits.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237f970
void PlayerHasAtLeastNumMilitaryUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237f970: ret
    */
    xp2::unimplemented(0x237f970);
}

// XP2 pending 0x237fb40
// XP2 pending 0x237fbc0
PlayerHasAtLeastNumMilitaryUnits::~PlayerHasAtLeastNumMilitaryUnits() {
    /* XP2 assembly
    0x237fb40: push   r15
    0x237fb42: push   r14
    0x237fb44: push   rbx
    0x237fb45: mov    r15,rdi
    0x237fb48: mov    rax,QWORD PTR [rip+0x179be01]        # 3b1b950 <vtable for GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits+0xef480>
    0x237fb4f: add    rax,0x10
    0x237fb53: mov    QWORD PTR [r15],rax
    0x237fb56: lea    r14,[r15+0x90]
    0x237fb5d: mov    rdi,r14
    0x237fb60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237fb65: lea    rbx,[r15+0xa0]
    0x237fb6c: mov    rdi,rbx
    0x237fb6f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237fb74: mov    rdi,rbx
    0x237fb77: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237fb7c: mov    rdi,r14
    0x237fb7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237fb84: mov    rdi,r15
    0x237fb87: pop    rbx
    0x237fb88: pop    r14
    0x237fb8a: pop    r15
    0x237fb8c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237fb91: mov    rbx,rax
    0x237fb94: lea    rdi,[r15+0xa0]
    0x237fb9b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237fba0: mov    rdi,r14
    0x237fba3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237fba8: mov    rdi,r15
    0x237fbab: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237fbb0: mov    rdi,rbx
    0x237fbb3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x237fbc0: push   rbx
    0x237fbc1: mov    rbx,rdi
    0x237fbc4: call   1f8ca00 <GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits::~PlayerHasAtLeastNumMilitaryUnits()@plt>
    0x237fbc9: mov    rdi,rbx
    0x237fbcc: pop    rbx
    0x237fbcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237fb40);
}

} // namespace xp2::GameEffects::Requirements

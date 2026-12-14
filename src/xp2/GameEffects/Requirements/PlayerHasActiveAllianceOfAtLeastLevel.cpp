#include "xp2/GameEffects/Requirements/PlayerHasActiveAllianceOfAtLeastLevel.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bbbb0
// XP2 pending 0x23bbc60
PlayerHasActiveAllianceOfAtLeastLevel::~PlayerHasActiveAllianceOfAtLeastLevel() {
    /* XP2 assembly
    0x23bbbb0: push   r15
    0x23bbbb2: push   r14
    0x23bbbb4: push   r12
    0x23bbbb6: push   rbx
    0x23bbbb7: push   rax
    0x23bbbb8: mov    r12,rdi
    0x23bbbbb: mov    rax,QWORD PTR [rip+0x174c596]        # 3b08158 <vtable for GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel+0xd4a68>
    0x23bbbc2: add    rax,0x10
    0x23bbbc6: mov    QWORD PTR [r12],rax
    0x23bbbca: lea    r14,[r12+0x90]
    0x23bbbd2: mov    rdi,r14
    0x23bbbd5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bbbda: lea    r15,[r12+0xa0]
    0x23bbbe2: mov    rdi,r15
    0x23bbbe5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bbbea: lea    rbx,[r12+0xb0]
    0x23bbbf2: mov    rdi,rbx
    0x23bbbf5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bbbfa: mov    rdi,rbx
    0x23bbbfd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc02: mov    rdi,r15
    0x23bbc05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc0a: mov    rdi,r14
    0x23bbc0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc12: mov    rdi,r12
    0x23bbc15: add    rsp,0x8
    0x23bbc19: pop    rbx
    0x23bbc1a: pop    r12
    0x23bbc1c: pop    r14
    0x23bbc1e: pop    r15
    0x23bbc20: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bbc25: mov    rbx,rax
    0x23bbc28: lea    rdi,[r12+0xb0]
    0x23bbc30: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc35: lea    rdi,[r12+0xa0]
    0x23bbc3d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc42: mov    rdi,r14
    0x23bbc45: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc4a: mov    rdi,r12
    0x23bbc4d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bbc52: mov    rdi,rbx
    0x23bbc55: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bbc60: push   rbx
    0x23bbc61: mov    rbx,rdi
    0x23bbc64: call   1f67530 <GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel::~PlayerHasActiveAllianceOfAtLeastLevel()@plt>
    0x23bbc69: mov    rdi,rbx
    0x23bbc6c: pop    rbx
    0x23bbc6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bbbb0);
}

// XP2 pending 0x23bbc80
const char * PlayerHasActiveAllianceOfAtLeastLevel::GetTypeName() {
    /* XP2 assembly
    0x23bbc80: lea    rax,[rip+0xae44d6]        # 2ea015d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaa2d>
    0x23bbc87: ret
    */
    xp2::unimplemented(0x23bbc80);
}

// XP2 pending 0x23bbc90
void PlayerHasActiveAllianceOfAtLeastLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bbc90: ret
    */
    xp2::unimplemented(0x23bbc90);
}

} // namespace xp2::GameEffects::Requirements

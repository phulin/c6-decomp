#include "xp2/GameEffects/Requirements/PlayerIncomeLead.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2385970
const char * PlayerIncomeLead::GetTypeName() {
    /* XP2 assembly
    0x2385970: lea    rax,[rip+0xb1706a]        # 2e9c9e1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x72b1>
    0x2385977: ret
    */
    xp2::unimplemented(0x2385970);
}

// XP2 pending 0x2385980
void PlayerIncomeLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2385980: ret
    */
    xp2::unimplemented(0x2385980);
}

// XP2 pending 0x2385b20
// XP2 pending 0x2385b80
PlayerIncomeLead::~PlayerIncomeLead() {
    /* XP2 assembly
    0x2385b20: push   r15
    0x2385b22: push   r14
    0x2385b24: push   rbx
    0x2385b25: mov    rbx,rdi
    0x2385b28: mov    rax,QWORD PTR [rip+0x1787f81]        # 3b0dab0 <vtable for GameEffects::Requirements::PlayerIncomeLead+0xe0810>
    0x2385b2f: add    rax,0x10
    0x2385b33: mov    QWORD PTR [rbx],rax
    0x2385b36: lea    r14,[rbx+0x90]
    0x2385b3d: mov    rdi,r14
    0x2385b40: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2385b45: mov    rdi,r14
    0x2385b48: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385b4d: mov    rdi,rbx
    0x2385b50: pop    rbx
    0x2385b51: pop    r14
    0x2385b53: pop    r15
    0x2385b55: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2385b5a: mov    r15,rax
    0x2385b5d: mov    rdi,r14
    0x2385b60: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385b65: mov    rdi,rbx
    0x2385b68: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2385b6d: mov    rdi,r15
    0x2385b70: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2385b80: push   rbx
    0x2385b81: mov    rbx,rdi
    0x2385b84: call   1fb4cf0 <GameEffects::Requirements::PlayerIncomeLead::~PlayerIncomeLead()@plt>
    0x2385b89: mov    rdi,rbx
    0x2385b8c: pop    rbx
    0x2385b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2385b20);
}

} // namespace xp2::GameEffects::Requirements

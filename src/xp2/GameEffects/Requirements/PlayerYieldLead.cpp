#include "xp2/GameEffects/Requirements/PlayerYieldLead.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2389a30
const char * PlayerYieldLead::GetTypeName() {
    /* XP2 assembly
    0x2389a30: lea    rax,[rip+0xb1338c]        # 2e9cdc3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7693>
    0x2389a37: ret
    */
    xp2::unimplemented(0x2389a30);
}

// XP2 pending 0x2389a40
void PlayerYieldLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2389a40: ret
    */
    xp2::unimplemented(0x2389a40);
}

// XP2 pending 0x2389c10
// XP2 pending 0x2389c70
PlayerYieldLead::~PlayerYieldLead() {
    /* XP2 assembly
    0x2389c10: push   r15
    0x2389c12: push   r14
    0x2389c14: push   rbx
    0x2389c15: mov    rbx,rdi
    0x2389c18: mov    rax,QWORD PTR [rip+0x1782db1]        # 3b0c9d0 <vtable for GameEffects::Requirements::PlayerYieldLead+0xdea30>
    0x2389c1f: add    rax,0x10
    0x2389c23: mov    QWORD PTR [rbx],rax
    0x2389c26: lea    r14,[rbx+0x98]
    0x2389c2d: mov    rdi,r14
    0x2389c30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2389c35: mov    rdi,r14
    0x2389c38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389c3d: mov    rdi,rbx
    0x2389c40: pop    rbx
    0x2389c41: pop    r14
    0x2389c43: pop    r15
    0x2389c45: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2389c4a: mov    r15,rax
    0x2389c4d: mov    rdi,r14
    0x2389c50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389c55: mov    rdi,rbx
    0x2389c58: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2389c5d: mov    rdi,r15
    0x2389c60: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2389c70: push   rbx
    0x2389c71: mov    rbx,rdi
    0x2389c74: call   1f94220 <GameEffects::Requirements::PlayerYieldLead::~PlayerYieldLead()@plt>
    0x2389c79: mov    rdi,rbx
    0x2389c7c: pop    rbx
    0x2389c7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2389c10);
}

} // namespace xp2::GameEffects::Requirements

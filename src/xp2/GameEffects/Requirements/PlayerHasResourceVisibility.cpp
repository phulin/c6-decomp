#include "xp2/GameEffects/Requirements/PlayerHasResourceVisibility.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2384ed0
const char * PlayerHasResourceVisibility::GetTypeName() {
    /* XP2 assembly
    0x2384ed0: lea    rax,[rip+0xb17a96]        # 2e9c96d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x723d>
    0x2384ed7: ret
    */
    xp2::unimplemented(0x2384ed0);
}

// XP2 pending 0x2384ee0
void PlayerHasResourceVisibility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2384ee0: ret
    */
    xp2::unimplemented(0x2384ee0);
}

// XP2 pending 0x2385000
// XP2 pending 0x2385060
PlayerHasResourceVisibility::~PlayerHasResourceVisibility() {
    /* XP2 assembly
    0x2385000: push   r15
    0x2385002: push   r14
    0x2385004: push   rbx
    0x2385005: mov    rbx,rdi
    0x2385008: mov    rax,QWORD PTR [rip+0x1798f11]        # 3b1df20 <vtable for GameEffects::Requirements::PlayerHasResourceVisibility+0xf0ef0>
    0x238500f: add    rax,0x10
    0x2385013: mov    QWORD PTR [rbx],rax
    0x2385016: lea    r14,[rbx+0x90]
    0x238501d: mov    rdi,r14
    0x2385020: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2385025: mov    rdi,r14
    0x2385028: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238502d: mov    rdi,rbx
    0x2385030: pop    rbx
    0x2385031: pop    r14
    0x2385033: pop    r15
    0x2385035: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238503a: mov    r15,rax
    0x238503d: mov    rdi,r14
    0x2385040: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385045: mov    rdi,rbx
    0x2385048: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238504d: mov    rdi,r15
    0x2385050: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2385060: push   rbx
    0x2385061: mov    rbx,rdi
    0x2385064: call   1e25710 <GameEffects::Requirements::PlayerHasResourceVisibility::~PlayerHasResourceVisibility()@plt>
    0x2385069: mov    rdi,rbx
    0x238506c: pop    rbx
    0x238506d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2385000);
}

} // namespace xp2::GameEffects::Requirements

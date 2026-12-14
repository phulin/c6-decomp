#include "xp2/GameEffects/Requirements/PlayerHasDarkAge.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bcaf0
const char * PlayerHasDarkAge::GetTypeName() {
    /* XP2 assembly
    0x23bcaf0: lea    rax,[rip+0xae3725]        # 2ea021c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaaec>
    0x23bcaf7: ret
    */
    xp2::unimplemented(0x23bcaf0);
}

// XP2 pending 0x23bcb00
void PlayerHasDarkAge::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bcb00: ret
    */
    xp2::unimplemented(0x23bcb00);
}

// XP2 pending 0x23bcbc0
// XP2 pending 0x23bcc20
PlayerHasDarkAge::~PlayerHasDarkAge() {
    /* XP2 assembly
    0x23bcbc0: push   r15
    0x23bcbc2: push   r14
    0x23bcbc4: push   rbx
    0x23bcbc5: mov    rbx,rdi
    0x23bcbc8: mov    rax,QWORD PTR [rip+0x1758ed1]        # 3b15aa0 <vtable for GameEffects::Requirements::PlayerHasDarkAge+0xe2070>
    0x23bcbcf: add    rax,0x10
    0x23bcbd3: mov    QWORD PTR [rbx],rax
    0x23bcbd6: lea    r14,[rbx+0x88]
    0x23bcbdd: mov    rdi,r14
    0x23bcbe0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bcbe5: mov    rdi,r14
    0x23bcbe8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bcbed: mov    rdi,rbx
    0x23bcbf0: pop    rbx
    0x23bcbf1: pop    r14
    0x23bcbf3: pop    r15
    0x23bcbf5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bcbfa: mov    r15,rax
    0x23bcbfd: mov    rdi,r14
    0x23bcc00: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bcc05: mov    rdi,rbx
    0x23bcc08: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bcc0d: mov    rdi,r15
    0x23bcc10: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bcc20: push   rbx
    0x23bcc21: mov    rbx,rdi
    0x23bcc24: call   1f2d8f0 <GameEffects::Requirements::PlayerHasDarkAge::~PlayerHasDarkAge()@plt>
    0x23bcc29: mov    rdi,rbx
    0x23bcc2c: pop    rbx
    0x23bcc2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bcbc0);
}

} // namespace xp2::GameEffects::Requirements

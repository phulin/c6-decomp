#include "xp2/GameEffects/Effects/GrantAbility.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2369910
const char * GrantAbility::GetTypeName() {
    /* XP2 assembly
    0x2369910: lea    rax,[rip+0xaa9fb5]        # 2e138cc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e1c>
    0x2369917: ret
    */
    xp2::unimplemented(0x2369910);
}

// XP2 pending 0x2369920
void GrantAbility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369920: ret
    */
    xp2::unimplemented(0x2369920);
}

// XP2 pending 0x2434330
GrantAbility::~GrantAbility() {
    /* XP2 assembly
    0x2434330: push   rbx
    0x2434331: mov    rbx,rdi
    0x2434334: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434339: mov    rdi,rbx
    0x243433c: pop    rbx
    0x243433d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434330);
}

// XP2 pending 0x24e19a0
GrantAbility::GrantAbility() {
    /* XP2 assembly
    0x24e19a0: push   rbx
    0x24e19a1: mov    rbx,rdi
    0x24e19a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e19a9: mov    rax,QWORD PTR [rip+0x163c280]        # 3b1dc30 <vtable for GameEffects::Effects::GrantAbility+0xd6140>
    0x24e19b0: add    rax,0x10
    0x24e19b4: mov    QWORD PTR [rbx],rax
    0x24e19b7: pop    rbx
    0x24e19b8: ret
    */
    xp2::unimplemented(0x24e19a0);
}

} // namespace xp2::GameEffects::Effects

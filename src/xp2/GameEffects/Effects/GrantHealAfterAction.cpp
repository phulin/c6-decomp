#include "xp2/GameEffects/Effects/GrantHealAfterAction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236b9a0
const char * GrantHealAfterAction::GetTypeName() {
    /* XP2 assembly
    0x236b9a0: lea    rax,[rip+0xb2f63f]        # 2e9afe6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58b6>
    0x236b9a7: ret
    */
    xp2::unimplemented(0x236b9a0);
}

// XP2 pending 0x236b9b0
void GrantHealAfterAction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236b9b0: ret
    */
    xp2::unimplemented(0x236b9b0);
}

// XP2 pending 0x2434630
GrantHealAfterAction::~GrantHealAfterAction() {
    /* XP2 assembly
    0x2434630: push   rbx
    0x2434631: mov    rbx,rdi
    0x2434634: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434639: mov    rdi,rbx
    0x243463c: pop    rbx
    0x243463d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434630);
}

// XP2 pending 0x24e8c50
GrantHealAfterAction::GrantHealAfterAction() {
    /* XP2 assembly
    0x24e8c50: push   rbx
    0x24e8c51: mov    rbx,rdi
    0x24e8c54: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e8c59: mov    rax,QWORD PTR [rip+0x1625370]        # 3b0dfd0 <vtable for GameEffects::Effects::GrantHealAfterAction+0xc57c8>
    0x24e8c60: add    rax,0x10
    0x24e8c64: mov    QWORD PTR [rbx],rax
    0x24e8c67: pop    rbx
    0x24e8c68: ret
    */
    xp2::unimplemented(0x24e8c50);
}

} // namespace xp2::GameEffects::Effects

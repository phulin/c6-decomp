#include "xp2/GameEffects/Effects/AdjustDisableHealing.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a45e0
const char * AdjustDisableHealing::GetTypeName() {
    /* XP2 assembly
    0x23a45e0: lea    rax,[rip+0xaf9add]        # 2e9e0c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8994>
    0x23a45e7: ret
    */
    xp2::unimplemented(0x23a45e0);
}

// XP2 pending 0x23a45f0
void AdjustDisableHealing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a45f0: ret
    */
    xp2::unimplemented(0x23a45f0);
}

// XP2 pending 0x2435d60
AdjustDisableHealing::~AdjustDisableHealing() {
    /* XP2 assembly
    0x2435d60: push   rbx
    0x2435d61: mov    rbx,rdi
    0x2435d64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435d69: mov    rdi,rbx
    0x2435d6c: pop    rbx
    0x2435d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435d60);
}

// XP2 pending 0x2580910
AdjustDisableHealing::AdjustDisableHealing() {
    /* XP2 assembly
    0x2580910: push   rbx
    0x2580911: mov    rbx,rdi
    0x2580914: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2580919: mov    rax,QWORD PTR [rip+0x15917f0]        # 3b12110 <vtable for GameEffects::Effects::AdjustDisableHealing+0xc0b18>
    0x2580920: add    rax,0x10
    0x2580924: mov    QWORD PTR [rbx],rax
    0x2580927: pop    rbx
    0x2580928: ret
    */
    xp2::unimplemented(0x2580910);
}

} // namespace xp2::GameEffects::Effects

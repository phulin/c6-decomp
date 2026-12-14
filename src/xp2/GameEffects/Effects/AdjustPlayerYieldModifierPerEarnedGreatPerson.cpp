#include "xp2/GameEffects/Effects/AdjustPlayerYieldModifierPerEarnedGreatPerson.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2352af0
const char * AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeName() {
    /* XP2 assembly
    0x2352af0: lea    rax,[rip+0xb45b31]        # 2e98628 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2ef8>
    0x2352af7: ret
    */
    xp2::unimplemented(0x2352af0);
}

// XP2 pending 0x2352b00
void AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352b00: ret
    */
    xp2::unimplemented(0x2352b00);
}

// XP2 pending 0x2432740
AdjustPlayerYieldModifierPerEarnedGreatPerson::~AdjustPlayerYieldModifierPerEarnedGreatPerson() {
    /* XP2 assembly
    0x2432740: push   rbx
    0x2432741: mov    rbx,rdi
    0x2432744: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432749: mov    rdi,rbx
    0x243274c: pop    rbx
    0x243274d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432740);
}

// XP2 pending 0x24a60d0
AdjustPlayerYieldModifierPerEarnedGreatPerson::AdjustPlayerYieldModifierPerEarnedGreatPerson() {
    /* XP2 assembly
    0x24a60d0: push   rbx
    0x24a60d1: mov    rbx,rdi
    0x24a60d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a60d9: mov    rax,QWORD PTR [rip+0x1677878]        # 3b1d958 <vtable for GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson+0xdcfb0>
    0x24a60e0: add    rax,0x10
    0x24a60e4: mov    QWORD PTR [rbx],rax
    0x24a60e7: pop    rbx
    0x24a60e8: ret
    */
    xp2::unimplemented(0x24a60d0);
}

} // namespace xp2::GameEffects::Effects

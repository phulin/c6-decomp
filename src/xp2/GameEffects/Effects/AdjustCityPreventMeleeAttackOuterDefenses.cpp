#include "xp2/GameEffects/Effects/AdjustCityPreventMeleeAttackOuterDefenses.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cf250
const char * AdjustCityPreventMeleeAttackOuterDefenses::GetTypeName() {
    /* XP2 assembly
    0x23cf250: lea    rax,[rip+0xad3123]        # 2ea237a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc4a>
    0x23cf257: ret
    */
    xp2::unimplemented(0x23cf250);
}

// XP2 pending 0x23cf260
void AdjustCityPreventMeleeAttackOuterDefenses::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf260: ret
    */
    xp2::unimplemented(0x23cf260);
}

// XP2 pending 0x2437710
AdjustCityPreventMeleeAttackOuterDefenses::~AdjustCityPreventMeleeAttackOuterDefenses() {
    /* XP2 assembly
    0x2437710: push   rbx
    0x2437711: mov    rbx,rdi
    0x2437714: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437719: mov    rdi,rbx
    0x243771c: pop    rbx
    0x243771d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437710);
}

// XP2 pending 0x25ecfa0
AdjustCityPreventMeleeAttackOuterDefenses::AdjustCityPreventMeleeAttackOuterDefenses() {
    /* XP2 assembly
    0x25ecfa0: push   rbx
    0x25ecfa1: mov    rbx,rdi
    0x25ecfa4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ecfa9: mov    rax,QWORD PTR [rip+0x152d2a8]        # 3b1a258 <vtable for GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses+0xc12e0>
    0x25ecfb0: add    rax,0x10
    0x25ecfb4: mov    QWORD PTR [rbx],rax
    0x25ecfb7: pop    rbx
    0x25ecfb8: ret
    */
    xp2::unimplemented(0x25ecfa0);
}

} // namespace xp2::GameEffects::Effects

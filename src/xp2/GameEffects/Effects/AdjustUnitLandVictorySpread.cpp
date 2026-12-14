#include "xp2/GameEffects/Effects/AdjustUnitLandVictorySpread.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359460
const char * AdjustUnitLandVictorySpread::GetTypeName() {
    /* XP2 assembly
    0x2359460: lea    rax,[rip+0xb3fcf5]        # 2e9915c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a2c>
    0x2359467: ret
    */
    xp2::unimplemented(0x2359460);
}

// XP2 pending 0x2359470
void AdjustUnitLandVictorySpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359470: ret
    */
    xp2::unimplemented(0x2359470);
}

// XP2 pending 0x2433290
AdjustUnitLandVictorySpread::~AdjustUnitLandVictorySpread() {
    /* XP2 assembly
    0x2433290: push   rbx
    0x2433291: mov    rbx,rdi
    0x2433294: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433299: mov    rdi,rbx
    0x243329c: pop    rbx
    0x243329d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433290);
}

// XP2 pending 0x24c0360
AdjustUnitLandVictorySpread::AdjustUnitLandVictorySpread() {
    /* XP2 assembly
    0x24c0360: push   rbx
    0x24c0361: mov    rbx,rdi
    0x24c0364: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c0369: mov    rax,QWORD PTR [rip+0x1649070]        # 3b093e0 <vtable for GameEffects::Effects::AdjustUnitLandVictorySpread+0xc5a48>
    0x24c0370: add    rax,0x10
    0x24c0374: mov    QWORD PTR [rbx],rax
    0x24c0377: pop    rbx
    0x24c0378: ret
    */
    xp2::unimplemented(0x24c0360);
}

} // namespace xp2::GameEffects::Effects

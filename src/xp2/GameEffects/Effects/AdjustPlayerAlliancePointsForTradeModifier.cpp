#include "xp2/GameEffects/Effects/AdjustPlayerAlliancePointsForTradeModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a58c0
const char * AdjustPlayerAlliancePointsForTradeModifier::GetTypeName() {
    /* XP2 assembly
    0x23a58c0: lea    rax,[rip+0xaf8ba2]        # 2e9e469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d39>
    0x23a58c7: ret
    */
    xp2::unimplemented(0x23a58c0);
}

// XP2 pending 0x23a58d0
void AdjustPlayerAlliancePointsForTradeModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a58d0: ret
    */
    xp2::unimplemented(0x23a58d0);
}

// XP2 pending 0x2435f50
AdjustPlayerAlliancePointsForTradeModifier::~AdjustPlayerAlliancePointsForTradeModifier() {
    /* XP2 assembly
    0x2435f50: push   rbx
    0x2435f51: mov    rbx,rdi
    0x2435f54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435f59: mov    rdi,rbx
    0x2435f5c: pop    rbx
    0x2435f5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435f50);
}

// XP2 pending 0x2585550
AdjustPlayerAlliancePointsForTradeModifier::AdjustPlayerAlliancePointsForTradeModifier() {
    /* XP2 assembly
    0x2585550: push   rbx
    0x2585551: mov    rbx,rdi
    0x2585554: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2585559: mov    rax,QWORD PTR [rip+0x158a7e0]        # 3b0fd40 <vtable for GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier+0xbde68>
    0x2585560: add    rax,0x10
    0x2585564: mov    QWORD PTR [rbx],rax
    0x2585567: pop    rbx
    0x2585568: ret
    */
    xp2::unimplemented(0x2585550);
}

} // namespace xp2::GameEffects::Effects

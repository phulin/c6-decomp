#include "xp2/GameEffects/Effects/AdjustCityYieldPerMajorTradePartner.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23496b0
const char * AdjustCityYieldPerMajorTradePartner::GetTypeName() {
    /* XP2 assembly
    0x23496b0: lea    rax,[rip+0xb4e10a]        # 2e977c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2091>
    0x23496b7: ret
    */
    xp2::unimplemented(0x23496b0);
}

// XP2 pending 0x23496c0
void AdjustCityYieldPerMajorTradePartner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23496c0: ret
    */
    xp2::unimplemented(0x23496c0);
}

// XP2 pending 0x2431740
AdjustCityYieldPerMajorTradePartner::~AdjustCityYieldPerMajorTradePartner() {
    /* XP2 assembly
    0x2431740: push   rbx
    0x2431741: mov    rbx,rdi
    0x2431744: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431749: mov    rdi,rbx
    0x243174c: pop    rbx
    0x243174d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431740);
}

// XP2 pending 0x247ed20
AdjustCityYieldPerMajorTradePartner::AdjustCityYieldPerMajorTradePartner() {
    /* XP2 assembly
    0x247ed20: push   rbx
    0x247ed21: mov    rbx,rdi
    0x247ed24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247ed29: mov    rax,QWORD PTR [rip+0x168ad00]        # 3b09a30 <vtable for GameEffects::Effects::AdjustCityYieldPerMajorTradePartner+0xcd858>
    0x247ed30: add    rax,0x10
    0x247ed34: mov    QWORD PTR [rbx],rax
    0x247ed37: add    rbx,0x8
    0x247ed3b: mov    rdi,rbx
    0x247ed3e: pop    rbx
    0x247ed3f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x247ed20);
}

} // namespace xp2::GameEffects::Effects

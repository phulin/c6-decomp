#include "xp2/GameEffects/Effects/AdjustCityCanPurchaseDistricts.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a2ba0
const char * AdjustCityCanPurchaseDistricts::GetTypeName() {
    /* XP2 assembly
    0x23a2ba0: lea    rax,[rip+0xafb2a2]        # 2e9de49 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8719>
    0x23a2ba7: ret
    */
    xp2::unimplemented(0x23a2ba0);
}

// XP2 pending 0x23a2bb0
void AdjustCityCanPurchaseDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2bb0: ret
    */
    xp2::unimplemented(0x23a2bb0);
}

// XP2 pending 0x2435a50
AdjustCityCanPurchaseDistricts::~AdjustCityCanPurchaseDistricts() {
    /* XP2 assembly
    0x2435a50: push   rbx
    0x2435a51: mov    rbx,rdi
    0x2435a54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435a59: mov    rdi,rbx
    0x2435a5c: pop    rbx
    0x2435a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435a50);
}

// XP2 pending 0x2578cd0
AdjustCityCanPurchaseDistricts::AdjustCityCanPurchaseDistricts() {
    /* XP2 assembly
    0x2578cd0: push   rbx
    0x2578cd1: mov    rbx,rdi
    0x2578cd4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2578cd9: mov    rax,QWORD PTR [rip+0x15a1ba8]        # 3b1a888 <vtable for GameEffects::Effects::AdjustCityCanPurchaseDistricts+0xca0d0>
    0x2578ce0: add    rax,0x10
    0x2578ce4: mov    QWORD PTR [rbx],rax
    0x2578ce7: pop    rbx
    0x2578ce8: ret
    */
    xp2::unimplemented(0x2578cd0);
}

} // namespace xp2::GameEffects::Effects

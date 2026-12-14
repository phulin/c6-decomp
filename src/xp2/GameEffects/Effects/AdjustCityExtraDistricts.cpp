#include "xp2/GameEffects/Effects/AdjustCityExtraDistricts.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23468a0
const char * AdjustCityExtraDistricts::GetTypeName() {
    /* XP2 assembly
    0x23468a0: lea    rax,[rip+0xb50afa]        # 2e973a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c71>
    0x23468a7: ret
    */
    xp2::unimplemented(0x23468a0);
}

// XP2 pending 0x23468b0
void AdjustCityExtraDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23468b0: ret
    */
    xp2::unimplemented(0x23468b0);
}

// XP2 pending 0x2431280
AdjustCityExtraDistricts::~AdjustCityExtraDistricts() {
    /* XP2 assembly
    0x2431280: push   rbx
    0x2431281: mov    rbx,rdi
    0x2431284: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431289: mov    rdi,rbx
    0x243128c: pop    rbx
    0x243128d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431280);
}

// XP2 pending 0x2472cf0
AdjustCityExtraDistricts::AdjustCityExtraDistricts() {
    /* XP2 assembly
    0x2472cf0: push   rbx
    0x2472cf1: mov    rbx,rdi
    0x2472cf4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2472cf9: mov    rax,QWORD PTR [rip+0x16ac7e0]        # 3b1f4e0 <vtable for GameEffects::Effects::AdjustCityExtraDistricts+0xe48e8>
    0x2472d00: add    rax,0x10
    0x2472d04: mov    QWORD PTR [rbx],rax
    0x2472d07: pop    rbx
    0x2472d08: ret
    */
    xp2::unimplemented(0x2472cf0);
}

} // namespace xp2::GameEffects::Effects

#include "xp2/GameEffects/Effects/AdjustCityAllYieldsChange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a25a0
const char * AdjustCityAllYieldsChange::GetTypeName() {
    /* XP2 assembly
    0x23a25a0: lea    rax,[rip+0xafb7f4]        # 2e9dd9b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x866b>
    0x23a25a7: ret
    */
    xp2::unimplemented(0x23a25a0);
}

// XP2 pending 0x23a25b0
void AdjustCityAllYieldsChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a25b0: ret
    */
    xp2::unimplemented(0x23a25b0);
}

// XP2 pending 0x2435990
AdjustCityAllYieldsChange::~AdjustCityAllYieldsChange() {
    /* XP2 assembly
    0x2435990: push   rbx
    0x2435991: mov    rbx,rdi
    0x2435994: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435999: mov    rdi,rbx
    0x243599c: pop    rbx
    0x243599d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435990);
}

// XP2 pending 0x2576c90
AdjustCityAllYieldsChange::AdjustCityAllYieldsChange() {
    /* XP2 assembly
    0x2576c90: push   rbx
    0x2576c91: mov    rbx,rdi
    0x2576c94: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2576c99: mov    rax,QWORD PTR [rip+0x15929c8]        # 3b09668 <vtable for GameEffects::Effects::AdjustCityAllYieldsChange+0xb9270>
    0x2576ca0: add    rax,0x10
    0x2576ca4: mov    QWORD PTR [rbx],rax
    0x2576ca7: pop    rbx
    0x2576ca8: ret
    */
    xp2::unimplemented(0x2576c90);
}

} // namespace xp2::GameEffects::Effects

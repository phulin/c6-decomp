#include "xp2/GameEffects/Effects/AdjustCityAlwaysLoyal.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a28e0
const char * AdjustCityAlwaysLoyal::GetTypeName() {
    /* XP2 assembly
    0x23a28e0: lea    rax,[rip+0xafb536]        # 2e9de1d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x86ed>
    0x23a28e7: ret
    */
    xp2::unimplemented(0x23a28e0);
}

// XP2 pending 0x23a28f0
void AdjustCityAlwaysLoyal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a28f0: ret
    */
    xp2::unimplemented(0x23a28f0);
}

// XP2 pending 0x24359f0
AdjustCityAlwaysLoyal::~AdjustCityAlwaysLoyal() {
    /* XP2 assembly
    0x24359f0: push   rbx
    0x24359f1: mov    rbx,rdi
    0x24359f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24359f9: mov    rdi,rbx
    0x24359fc: pop    rbx
    0x24359fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24359f0);
}

// XP2 pending 0x2577cb0
AdjustCityAlwaysLoyal::AdjustCityAlwaysLoyal() {
    /* XP2 assembly
    0x2577cb0: push   rbx
    0x2577cb1: mov    rbx,rdi
    0x2577cb4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2577cb9: mov    rax,QWORD PTR [rip+0x15a53a0]        # 3b1d060 <vtable for GameEffects::Effects::AdjustCityAlwaysLoyal+0xcca88>
    0x2577cc0: add    rax,0x10
    0x2577cc4: mov    QWORD PTR [rbx],rax
    0x2577cc7: pop    rbx
    0x2577cc8: ret
    */
    xp2::unimplemented(0x2577cb0);
}

} // namespace xp2::GameEffects::Effects

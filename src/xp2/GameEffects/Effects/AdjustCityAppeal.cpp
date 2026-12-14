#include "xp2/GameEffects/Effects/AdjustCityAppeal.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23462c0
const char * AdjustCityAppeal::GetTypeName() {
    /* XP2 assembly
    0x23462c0: lea    rax,[rip+0xb51082]        # 2e97349 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c19>
    0x23462c7: ret
    */
    xp2::unimplemented(0x23462c0);
}

// XP2 pending 0x23462d0
void AdjustCityAppeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23462d0: ret
    */
    xp2::unimplemented(0x23462d0);
}

// XP2 pending 0x24311f0
AdjustCityAppeal::~AdjustCityAppeal() {
    /* XP2 assembly
    0x24311f0: push   rbx
    0x24311f1: mov    rbx,rdi
    0x24311f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24311f9: mov    rdi,rbx
    0x24311fc: pop    rbx
    0x24311fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24311f0);
}

// XP2 pending 0x2471ca0
AdjustCityAppeal::AdjustCityAppeal() {
    /* XP2 assembly
    0x2471ca0: push   rbx
    0x2471ca1: mov    rbx,rdi
    0x2471ca4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2471ca9: mov    rax,QWORD PTR [rip+0x16aeed0]        # 3b20b80 <vtable for GameEffects::Effects::AdjustCityAppeal+0xe6168>
    0x2471cb0: add    rax,0x10
    0x2471cb4: mov    QWORD PTR [rbx],rax
    0x2471cb7: pop    rbx
    0x2471cb8: ret
    */
    xp2::unimplemented(0x2471ca0);
}

} // namespace xp2::GameEffects::Effects

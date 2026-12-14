#include "xp2/GameEffects/Effects/AdjustNumUnitsSupported.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234de10
const char * AdjustNumUnitsSupported::GetTypeName() {
    /* XP2 assembly
    0x234de10: lea    rax,[rip+0xb4a023]        # 2e97e3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x270a>
    0x234de17: ret
    */
    xp2::unimplemented(0x234de10);
}

// XP2 pending 0x234de20
void AdjustNumUnitsSupported::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234de20: ret
    */
    xp2::unimplemented(0x234de20);
}

// XP2 pending 0x2431f60
AdjustNumUnitsSupported::~AdjustNumUnitsSupported() {
    /* XP2 assembly
    0x2431f60: push   rbx
    0x2431f61: mov    rbx,rdi
    0x2431f64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431f69: mov    rdi,rbx
    0x2431f6c: pop    rbx
    0x2431f6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431f60);
}

// XP2 pending 0x2492140
AdjustNumUnitsSupported::AdjustNumUnitsSupported() {
    /* XP2 assembly
    0x2492140: push   rbx
    0x2492141: mov    rbx,rdi
    0x2492144: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2492149: mov    rax,QWORD PTR [rip+0x168e420]        # 3b20570 <vtable for GameEffects::Effects::AdjustNumUnitsSupported+0xe1ff8>
    0x2492150: add    rax,0x10
    0x2492154: mov    QWORD PTR [rbx],rax
    0x2492157: pop    rbx
    0x2492158: ret
    */
    xp2::unimplemented(0x2492140);
}

} // namespace xp2::GameEffects::Effects

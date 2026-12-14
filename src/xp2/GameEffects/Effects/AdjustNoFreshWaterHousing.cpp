#include "xp2/GameEffects/Effects/AdjustNoFreshWaterHousing.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234dd30
const char * AdjustNoFreshWaterHousing::GetTypeName() {
    /* XP2 assembly
    0x234dd30: lea    rax,[rip+0xb4a0d4]        # 2e97e0b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x26db>
    0x234dd37: ret
    */
    xp2::unimplemented(0x234dd30);
}

// XP2 pending 0x234dd40
void AdjustNoFreshWaterHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234dd40: ret
    */
    xp2::unimplemented(0x234dd40);
}

// XP2 pending 0x2431f40
AdjustNoFreshWaterHousing::~AdjustNoFreshWaterHousing() {
    /* XP2 assembly
    0x2431f40: push   rbx
    0x2431f41: mov    rbx,rdi
    0x2431f44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431f49: mov    rdi,rbx
    0x2431f4c: pop    rbx
    0x2431f4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431f40);
}

// XP2 pending 0x2491be0
AdjustNoFreshWaterHousing::AdjustNoFreshWaterHousing() {
    /* XP2 assembly
    0x2491be0: push   rbx
    0x2491be1: mov    rbx,rdi
    0x2491be4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2491be9: mov    rax,QWORD PTR [rip+0x1674128]        # 3b05d18 <vtable for GameEffects::Effects::AdjustNoFreshWaterHousing+0xc7840>
    0x2491bf0: add    rax,0x10
    0x2491bf4: mov    QWORD PTR [rbx],rax
    0x2491bf7: pop    rbx
    0x2491bf8: ret
    */
    xp2::unimplemented(0x2491be0);
}

} // namespace xp2::GameEffects::Effects

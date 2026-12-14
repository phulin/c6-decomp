#include "xp2/GameEffects/Effects/AdjustWaterHousing.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235c620
const char * AdjustWaterHousing::GetTypeName() {
    /* XP2 assembly
    0x235c620: lea    rax,[rip+0xb3d061]        # 2e99688 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f58>
    0x235c627: ret
    */
    xp2::unimplemented(0x235c620);
}

// XP2 pending 0x235c630
void AdjustWaterHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235c630: ret
    */
    xp2::unimplemented(0x235c630);
}

// XP2 pending 0x24338a0
AdjustWaterHousing::~AdjustWaterHousing() {
    /* XP2 assembly
    0x24338a0: push   rbx
    0x24338a1: mov    rbx,rdi
    0x24338a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24338a9: mov    rdi,rbx
    0x24338ac: pop    rbx
    0x24338ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24338a0);
}

// XP2 pending 0x24cd100
AdjustWaterHousing::AdjustWaterHousing() {
    /* XP2 assembly
    0x24cd100: push   rbx
    0x24cd101: mov    rbx,rdi
    0x24cd104: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24cd109: mov    rax,QWORD PTR [rip+0x1648560]        # 3b15670 <vtable for GameEffects::Effects::AdjustWaterHousing+0xd0528>
    0x24cd110: add    rax,0x10
    0x24cd114: mov    QWORD PTR [rbx],rax
    0x24cd117: pop    rbx
    0x24cd118: ret
    */
    xp2::unimplemented(0x24cd100);
}

} // namespace xp2::GameEffects::Effects

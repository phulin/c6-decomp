#include "xp2/GameEffects/Effects/AdjustReligionBuildingDiscount.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23537a0
const char * AdjustReligionBuildingDiscount::GetTypeName() {
    /* XP2 assembly
    0x23537a0: lea    rax,[rip+0xb44ff2]        # 2e98799 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3069>
    0x23537a7: ret
    */
    xp2::unimplemented(0x23537a0);
}

// XP2 pending 0x23537b0
void AdjustReligionBuildingDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23537b0: ret
    */
    xp2::unimplemented(0x23537b0);
}

// XP2 pending 0x24328a0
AdjustReligionBuildingDiscount::~AdjustReligionBuildingDiscount() {
    /* XP2 assembly
    0x24328a0: push   rbx
    0x24328a1: mov    rbx,rdi
    0x24328a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24328a9: mov    rdi,rbx
    0x24328ac: pop    rbx
    0x24328ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24328a0);
}

// XP2 pending 0x24a8ee0
AdjustReligionBuildingDiscount::AdjustReligionBuildingDiscount() {
    /* XP2 assembly
    0x24a8ee0: push   rbx
    0x24a8ee1: mov    rbx,rdi
    0x24a8ee4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a8ee9: mov    rax,QWORD PTR [rip+0x166d368]        # 3b16258 <vtable for GameEffects::Effects::AdjustReligionBuildingDiscount+0xd53d0>
    0x24a8ef0: add    rax,0x10
    0x24a8ef4: mov    QWORD PTR [rbx],rax
    0x24a8ef7: pop    rbx
    0x24a8ef8: ret
    */
    xp2::unimplemented(0x24a8ee0);
}

} // namespace xp2::GameEffects::Effects

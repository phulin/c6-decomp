#include "xp2/GameEffects/Effects/PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2370010
const char * PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeName() {
    /* XP2 assembly
    0x2370010: lea    rax,[rip+0xb2b5c1]        # 2e9b5d8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ea8>
    0x2370017: ret
    */
    xp2::unimplemented(0x2370010);
}

// XP2 pending 0x2370020
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370020: ret
    */
    xp2::unimplemented(0x2370020);
}

// XP2 pending 0x2434be0
PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::~PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept() {
    /* XP2 assembly
    0x2434be0: push   rbx
    0x2434be1: mov    rbx,rdi
    0x2434be4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434be9: mov    rdi,rbx
    0x2434bec: pop    rbx
    0x2434bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434be0);
}

// XP2 pending 0x24f6680
PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept() {
    /* XP2 assembly
    0x24f6680: push   rbx
    0x24f6681: mov    rbx,rdi
    0x24f6684: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f6689: mov    rax,QWORD PTR [rip+0x162ad18]        # 3b213a8 <vtable for GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept+0xd7310>
    0x24f6690: add    rax,0x10
    0x24f6694: mov    QWORD PTR [rbx],rax
    0x24f6697: pop    rbx
    0x24f6698: ret
    */
    xp2::unimplemented(0x24f6680);
}

} // namespace xp2::GameEffects::Effects

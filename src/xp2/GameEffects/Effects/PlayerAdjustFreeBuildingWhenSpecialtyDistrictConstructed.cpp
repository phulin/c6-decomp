#include "xp2/GameEffects/Effects/PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236ff90
const char * PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeName() {
    /* XP2 assembly
    0x236ff90: lea    rax,[rip+0xb2b5fa]        # 2e9b591 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5e61>
    0x236ff97: ret
    */
    xp2::unimplemented(0x236ff90);
}

// XP2 pending 0x236ffa0
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ffa0: ret
    */
    xp2::unimplemented(0x236ffa0);
}

// XP2 pending 0x2434bc0
PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::~PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed() {
    /* XP2 assembly
    0x2434bc0: push   rbx
    0x2434bc1: mov    rbx,rdi
    0x2434bc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434bc9: mov    rdi,rbx
    0x2434bcc: pop    rbx
    0x2434bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434bc0);
}

// XP2 pending 0x24f6120
PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed() {
    /* XP2 assembly
    0x24f6120: push   rbx
    0x24f6121: mov    rbx,rdi
    0x24f6124: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f6129: mov    rax,QWORD PTR [rip+0x1615738]        # 3b0b868 <vtable for GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed+0xc1870>
    0x24f6130: add    rax,0x10
    0x24f6134: mov    QWORD PTR [rbx],rax
    0x24f6137: pop    rbx
    0x24f6138: ret
    */
    xp2::unimplemented(0x24f6120);
}

} // namespace xp2::GameEffects::Effects

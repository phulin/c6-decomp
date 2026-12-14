#include "xp2/GameEffects/Effects/AdjustPlayerSuzerainFavorByBonusType.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d5190
const char * AdjustPlayerSuzerainFavorByBonusType::GetTypeName() {
    /* XP2 assembly
    0x23d5190: lea    rax,[rip+0xace38d]        # 2ea3524 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xddf4>
    0x23d5197: ret
    */
    xp2::unimplemented(0x23d5190);
}

// XP2 pending 0x23d51a0
void AdjustPlayerSuzerainFavorByBonusType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d51a0: ret
    */
    xp2::unimplemented(0x23d51a0);
}

// XP2 pending 0x2438080
AdjustPlayerSuzerainFavorByBonusType::~AdjustPlayerSuzerainFavorByBonusType() {
    /* XP2 assembly
    0x2438080: push   rbx
    0x2438081: mov    rbx,rdi
    0x2438084: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438089: mov    rdi,rbx
    0x243808c: pop    rbx
    0x243808d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438080);
}

// XP2 pending 0x2605c40
AdjustPlayerSuzerainFavorByBonusType::AdjustPlayerSuzerainFavorByBonusType() {
    /* XP2 assembly
    0x2605c40: push   rbx
    0x2605c41: mov    rbx,rdi
    0x2605c44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2605c49: mov    rax,QWORD PTR [rip+0x150da40]        # 3b13690 <vtable for GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType+0xb7968>
    0x2605c50: add    rax,0x10
    0x2605c54: mov    QWORD PTR [rbx],rax
    0x2605c57: pop    rbx
    0x2605c58: ret
    */
    xp2::unimplemented(0x2605c40);
}

} // namespace xp2::GameEffects::Effects

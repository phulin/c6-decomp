#include "xp2/GameEffects/Effects/AdjustPlayerSendInfluenceTokenFavorByBonusType.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d4d90
const char * AdjustPlayerSendInfluenceTokenFavorByBonusType::GetTypeName() {
    /* XP2 assembly
    0x23d4d90: lea    rax,[rip+0xace6ba]        # 2ea3451 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdd21>
    0x23d4d97: ret
    */
    xp2::unimplemented(0x23d4d90);
}

// XP2 pending 0x23d4da0
void AdjustPlayerSendInfluenceTokenFavorByBonusType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4da0: ret
    */
    xp2::unimplemented(0x23d4da0);
}

// XP2 pending 0x2438000
AdjustPlayerSendInfluenceTokenFavorByBonusType::~AdjustPlayerSendInfluenceTokenFavorByBonusType() {
    /* XP2 assembly
    0x2438000: push   rbx
    0x2438001: mov    rbx,rdi
    0x2438004: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438009: mov    rdi,rbx
    0x243800c: pop    rbx
    0x243800d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438000);
}

// XP2 pending 0x26046c0
AdjustPlayerSendInfluenceTokenFavorByBonusType::AdjustPlayerSendInfluenceTokenFavorByBonusType() {
    /* XP2 assembly
    0x26046c0: push   rbx
    0x26046c1: mov    rbx,rdi
    0x26046c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26046c9: mov    rax,QWORD PTR [rip+0x150e9b0]        # 3b13080 <vtable for GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType+0xb75d8>
    0x26046d0: add    rax,0x10
    0x26046d4: mov    QWORD PTR [rbx],rax
    0x26046d7: pop    rbx
    0x26046d8: ret
    */
    xp2::unimplemented(0x26046c0);
}

} // namespace xp2::GameEffects::Effects

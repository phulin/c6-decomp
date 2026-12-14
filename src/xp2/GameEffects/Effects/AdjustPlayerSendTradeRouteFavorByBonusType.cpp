#include "xp2/GameEffects/Effects/AdjustPlayerSendTradeRouteFavorByBonusType.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d4ee0
const char * AdjustPlayerSendTradeRouteFavorByBonusType::GetTypeName() {
    /* XP2 assembly
    0x23d4ee0: lea    rax,[rip+0xace5a8]        # 2ea348f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdd5f>
    0x23d4ee7: ret
    */
    xp2::unimplemented(0x23d4ee0);
}

// XP2 pending 0x23d4ef0
void AdjustPlayerSendTradeRouteFavorByBonusType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4ef0: ret
    */
    xp2::unimplemented(0x23d4ef0);
}

// XP2 pending 0x2438020
AdjustPlayerSendTradeRouteFavorByBonusType::~AdjustPlayerSendTradeRouteFavorByBonusType() {
    /* XP2 assembly
    0x2438020: push   rbx
    0x2438021: mov    rbx,rdi
    0x2438024: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438029: mov    rdi,rbx
    0x243802c: pop    rbx
    0x243802d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438020);
}

// XP2 pending 0x2604c40
AdjustPlayerSendTradeRouteFavorByBonusType::AdjustPlayerSendTradeRouteFavorByBonusType() {
    /* XP2 assembly
    0x2604c40: push   rbx
    0x2604c41: mov    rbx,rdi
    0x2604c44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2604c49: mov    rax,QWORD PTR [rip+0x15103d8]        # 3b15028 <vtable for GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType+0xb94e0>
    0x2604c50: add    rax,0x10
    0x2604c54: mov    QWORD PTR [rbx],rax
    0x2604c57: pop    rbx
    0x2604c58: ret
    */
    xp2::unimplemented(0x2604c40);
}

} // namespace xp2::GameEffects::Effects

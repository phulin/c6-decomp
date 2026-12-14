#include "xp2/GameEffects/Effects/DiplomacyTradeRelations.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23acfa0
const char * DiplomacyTradeRelations::GetTypeName() {
    /* XP2 assembly
    0x23acfa0: lea    rax,[rip+0xaf2442]        # 2e9f3e9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cb9>
    0x23acfa7: ret
    */
    xp2::unimplemented(0x23acfa0);
}

// XP2 pending 0x23acfb0
void DiplomacyTradeRelations::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23acfb0: ret
    */
    xp2::unimplemented(0x23acfb0);
}

// XP2 pending 0x2436bb0
DiplomacyTradeRelations::~DiplomacyTradeRelations() {
    /* XP2 assembly
    0x2436bb0: push   rbx
    0x2436bb1: mov    rbx,rdi
    0x2436bb4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436bb9: mov    rdi,rbx
    0x2436bbc: pop    rbx
    0x2436bbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436bb0);
}

// XP2 pending 0x2436bd0
const char * DiplomacyTradeRelations::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436bd0: lea    rax,[rip+0xa6f0a9]        # 2ea5c80 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10550>
    0x2436bd7: ret
    */
    xp2::unimplemented(0x2436bd0);
}

} // namespace xp2::GameEffects::Effects

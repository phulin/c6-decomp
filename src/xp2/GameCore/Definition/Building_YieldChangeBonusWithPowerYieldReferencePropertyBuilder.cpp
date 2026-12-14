#include "xp2/GameCore/Definition/Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287c20
const char * Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287c20: lea    rax,[rip+0xbbfa2f]        # 2e47656 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11a36>
    0x2287c27: ret
    */
    xp2::unimplemented(0x2287c20);
}

// XP2 pending 0x2287c60
void Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldChangeBonusWithPower * building_YieldChangeBonusWithPower, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2287c60: jmp    1e81f00 <GameCore::Definition::Building_YieldChangeBonusWithPower::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2287c60);
}

} // namespace xp2::GameCore::Definition

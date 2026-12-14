#include "xp2/GameCore/Definition/DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228cb00
const char * DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228cb00: lea    rax,[rip+0xbbcf21]        # 2e49a28 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13e08>
    0x228cb07: ret
    */
    xp2::unimplemented(0x228cb00);
}

// XP2 pending 0x228cb10
void DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) {
    /* XP2 assembly
    0x228cb10: jmp    1f63a80 <GameCore::Definition::DiplomaticTriggeredTransition::SetOpponentCivLevelReference(GameCore::Definition::CivilizationLevel const*)@plt>
    */
    xp2::unimplemented(0x228cb10);
}

} // namespace xp2::GameCore::Definition

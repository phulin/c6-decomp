#include "xp2/GameCore/Definition/GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22959f0
const char * GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22959f0: lea    rax,[rip+0xbb7dd8]        # 2e4d7cf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17baf>
    0x22959f7: ret
    */
    xp2::unimplemented(0x22959f0);
}

// XP2 pending 0x2295a30
void GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotionCondition * governorPromotionCondition, const GameCore::Definition::Era * earliestGameEraReference) {
    /* XP2 assembly
    0x2295a30: jmp    1e5cb30 <GameCore::Definition::GovernorPromotionCondition::SetEarliestGameEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2295a30);
}

} // namespace xp2::GameCore::Definition

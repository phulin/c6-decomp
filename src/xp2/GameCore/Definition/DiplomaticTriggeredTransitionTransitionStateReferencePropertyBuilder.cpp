#include "xp2/GameCore/Definition/DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228cb30
const char * DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228cb30: lea    rax,[rip+0xbbcfbb]        # 2e49af2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13ed2>
    0x228cb37: ret
    */
    xp2::unimplemented(0x228cb30);
}

// XP2 pending 0x228cb40
void DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticState * transitionStateReference) {
    /* XP2 assembly
    0x228cb40: jmp    1f68630 <GameCore::Definition::DiplomaticTriggeredTransition::SetTransitionStateReference(GameCore::Definition::DiplomaticState const*)@plt>
    */
    xp2::unimplemented(0x228cb40);
}

} // namespace xp2::GameCore::Definition

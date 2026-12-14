#include "xp2/GameCore/Definition/DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228cb60
const char * DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228cb60: lea    rax,[rip+0xbbd03d]        # 2e49ba4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13f84>
    0x228cb67: ret
    */
    xp2::unimplemented(0x228cb60);
}

// XP2 pending 0x228cbc0
void DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticTrigger * triggerReference) {
    /* XP2 assembly
    0x228cbc0: jmp    1f296d0 <GameCore::Definition::DiplomaticTriggeredTransition::SetTriggerReference(GameCore::Definition::DiplomaticTrigger const*)@plt>
    */
    xp2::unimplemented(0x228cbc0);
}

} // namespace xp2::GameCore::Definition

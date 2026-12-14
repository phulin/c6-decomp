#include "xp2/GameCore/Definition/DiplomaticStateTransitionTransitionStateReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228ca10
const char * DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228ca10: lea    rax,[rip+0xbbcdaf]        # 2e497c6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13ba6>
    0x228ca17: ret
    */
    xp2::unimplemented(0x228ca10);
}

// XP2 pending 0x228ca20
void DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * transitionStateReference) {
    /* XP2 assembly
    0x228ca20: jmp    1e0b990 <GameCore::Definition::DiplomaticStateTransition::SetTransitionStateReference(GameCore::Definition::DiplomaticState const*)@plt>
    */
    xp2::unimplemented(0x228ca20);
}

} // namespace xp2::GameCore::Definition

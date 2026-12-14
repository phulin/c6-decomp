#include "xp2/GameCore/Definition/DiplomaticStateActionTransitionStateReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228c990
const char * DiplomaticStateActionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c990: lea    rax,[rip+0xbbccdb]        # 2e49672 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13a52>
    0x228c997: ret
    */
    xp2::unimplemented(0x228c990);
}

// XP2 pending 0x228c9a0
void DiplomaticStateActionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticState * transitionStateReference) {
    /* XP2 assembly
    0x228c9a0: jmp    1e62bc0 <GameCore::Definition::DiplomaticStateAction::SetTransitionStateReference(GameCore::Definition::DiplomaticState const*)@plt>
    */
    xp2::unimplemented(0x228c9a0);
}

} // namespace xp2::GameCore::Definition

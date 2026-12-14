#include "xp2/GameCore/Definition/DiplomaticStateTransitionBaseStateReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228c9c0
const char * DiplomaticStateTransitionBaseStateReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c9c0: lea    rax,[rip+0xbbcd57]        # 2e4971e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13afe>
    0x228c9c7: ret
    */
    xp2::unimplemented(0x228c9c0);
}

// XP2 pending 0x228c9f0
void DiplomaticStateTransitionBaseStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * baseStateReference) {
    /* XP2 assembly
    0x228c9f0: jmp    1ed2b30 <GameCore::Definition::DiplomaticStateTransition::SetBaseStateReference(GameCore::Definition::DiplomaticState const*)@plt>
    */
    xp2::unimplemented(0x228c9f0);
}

} // namespace xp2::GameCore::Definition

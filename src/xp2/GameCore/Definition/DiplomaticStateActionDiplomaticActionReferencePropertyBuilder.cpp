#include "xp2/GameCore/Definition/DiplomaticStateActionDiplomaticActionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228c940
const char * DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c940: lea    rax,[rip+0xbbcc70]        # 2e495b7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13997>
    0x228c947: ret
    */
    xp2::unimplemented(0x228c940);
}

// XP2 pending 0x228c970
void DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticAction * diplomaticActionReference) {
    /* XP2 assembly
    0x228c970: jmp    1f63560 <GameCore::Definition::DiplomaticStateAction::SetDiplomaticActionReference(GameCore::Definition::DiplomaticAction const*)@plt>
    */
    xp2::unimplemented(0x228c970);
}

} // namespace xp2::GameCore::Definition

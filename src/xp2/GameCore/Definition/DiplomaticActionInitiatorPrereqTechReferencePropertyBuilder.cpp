#include "xp2/GameCore/Definition/DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228bc50
const char * DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bc50: lea    rax,[rip+0xbbd11b]        # 2e48d72 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13152>
    0x228bc57: ret
    */
    xp2::unimplemented(0x228bc50);
}

// XP2 pending 0x228bc60
void DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * initiatorPrereqTechReference) {
    /* XP2 assembly
    0x228bc60: jmp    1f50e80 <GameCore::Definition::DiplomaticAction::SetInitiatorPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x228bc60);
}

} // namespace xp2::GameCore::Definition

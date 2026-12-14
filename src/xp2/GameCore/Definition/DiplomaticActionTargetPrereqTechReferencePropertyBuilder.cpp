#include "xp2/GameCore/Definition/DiplomaticActionTargetPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228bcb0
const char * DiplomaticActionTargetPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bcb0: lea    rax,[rip+0xbbd202]        # 2e48eb9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13299>
    0x228bcb7: ret
    */
    xp2::unimplemented(0x228bcb0);
}

// XP2 pending 0x228bcc0
void DiplomaticActionTargetPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * targetPrereqTechReference) {
    /* XP2 assembly
    0x228bcc0: jmp    1ec3950 <GameCore::Definition::DiplomaticAction::SetTargetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x228bcc0);
}

} // namespace xp2::GameCore::Definition

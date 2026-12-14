#include "xp2/GameCore/Definition/DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228bc20
const char * DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bc20: lea    rax,[rip+0xbbd0ab]        # 2e48cd2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x130b2>
    0x228bc27: ret
    */
    xp2::unimplemented(0x228bc20);
}

// XP2 pending 0x228bc30
void DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorPrereqCivicReference) {
    /* XP2 assembly
    0x228bc30: jmp    1ef1cd0 <GameCore::Definition::DiplomaticAction::SetInitiatorPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x228bc30);
}

} // namespace xp2::GameCore::Definition

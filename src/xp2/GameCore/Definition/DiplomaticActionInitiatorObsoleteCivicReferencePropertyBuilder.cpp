#include "xp2/GameCore/Definition/DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228bbd0
const char * DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bbd0: lea    rax,[rip+0xbbd059]        # 2e48c30 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13010>
    0x228bbd7: ret
    */
    xp2::unimplemented(0x228bbd0);
}

// XP2 pending 0x228bc00
void DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorObsoleteCivicReference) {
    /* XP2 assembly
    0x228bc00: jmp    1f79090 <GameCore::Definition::DiplomaticAction::SetInitiatorObsoleteCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x228bc00);
}

} // namespace xp2::GameCore::Definition

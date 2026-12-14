#include "xp2/GameCore/Definition/DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228c140
const char * DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c140: lea    rax,[rip+0xbbd122]        # 2e49269 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13649>
    0x228c147: ret
    */
    xp2::unimplemented(0x228c140);
}

// XP2 pending 0x228c1a0
void DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) {
    /* XP2 assembly
    0x228c1a0: jmp    1ef3ce0 <GameCore::Definition::DiplomaticStartState::SetOpponentCivLevelReference(GameCore::Definition::CivilizationLevel const*)@plt>
    */
    xp2::unimplemented(0x228c1a0);
}

} // namespace xp2::GameCore::Definition

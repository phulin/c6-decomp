#include "xp2/GameCore/Definition/DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228c1c0
const char * DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c1c0: lea    rax,[rip+0xbbd15a]        # 2e49321 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13701>
    0x228c1c7: ret
    */
    xp2::unimplemented(0x228c1c0);
}

// XP2 pending 0x228c1d0
void DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * playerCivLevelReference) {
    /* XP2 assembly
    0x228c1d0: jmp    1fb6b40 <GameCore::Definition::DiplomaticStartState::SetPlayerCivLevelReference(GameCore::Definition::CivilizationLevel const*)@plt>
    */
    xp2::unimplemented(0x228c1d0);
}

} // namespace xp2::GameCore::Definition

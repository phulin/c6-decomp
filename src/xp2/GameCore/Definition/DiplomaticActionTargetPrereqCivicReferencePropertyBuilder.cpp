#include "xp2/GameCore/Definition/DiplomaticActionTargetPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228bc80
const char * DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bc80: lea    rax,[rip+0xbbd195]        # 2e48e1c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x131fc>
    0x228bc87: ret
    */
    xp2::unimplemented(0x228bc80);
}

// XP2 pending 0x228bc90
void DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * targetPrereqCivicReference) {
    /* XP2 assembly
    0x228bc90: jmp    1f36ad0 <GameCore::Definition::DiplomaticAction::SetTargetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x228bc90);
}

} // namespace xp2::GameCore::Definition

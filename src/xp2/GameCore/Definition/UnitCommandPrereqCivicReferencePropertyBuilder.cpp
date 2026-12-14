#include "xp2/GameCore/Definition/UnitCommandPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324de0
const char * UnitCommandPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324de0: lea    rax,[rip+0xb3356a]        # 2e58351 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22731>
    0x2324de7: ret
    */
    xp2::unimplemented(0x2324de0);
}

// XP2 pending 0x2324df0
void UnitCommandPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2324df0: jmp    1ec6f20 <GameCore::Definition::UnitCommand::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2324df0);
}

} // namespace xp2::GameCore::Definition

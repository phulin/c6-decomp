#include "xp2/GameCore/Definition/UnitCommandPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324e10
const char * UnitCommandPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324e10: lea    rax,[rip+0xb335cc]        # 2e583e3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x227c3>
    0x2324e17: ret
    */
    xp2::unimplemented(0x2324e10);
}

// XP2 pending 0x2324e20
void UnitCommandPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2324e20: jmp    1e989e0 <GameCore::Definition::UnitCommand::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2324e20);
}

} // namespace xp2::GameCore::Definition

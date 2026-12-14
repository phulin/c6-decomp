#include "xp2/GameCore/Definition/HeroClassUnitCommandUnitCommandReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296be0
const char * HeroClassUnitCommandUnitCommandReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296be0: lea    rax,[rip+0xbb8165]        # 2e4ed4c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1912c>
    0x2296be7: ret
    */
    xp2::unimplemented(0x2296be0);
}

// XP2 pending 0x2296c40
void HeroClassUnitCommandUnitCommandReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::UnitCommand * unitCommandReference) {
    /* XP2 assembly
    0x2296c40: jmp    1e1b960 <GameCore::Definition::HeroClassUnitCommand::SetUnitCommandReference(GameCore::Definition::UnitCommand const*)@plt>
    */
    xp2::unimplemented(0x2296c40);
}

} // namespace xp2::GameCore::Definition

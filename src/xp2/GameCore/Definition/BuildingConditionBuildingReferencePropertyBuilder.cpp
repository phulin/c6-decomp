#include "xp2/GameCore/Definition/BuildingConditionBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287410
const char * BuildingConditionBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287410: lea    rax,[rip+0xbbf7f3]        # 2e46c0a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10fea>
    0x2287417: ret
    */
    xp2::unimplemented(0x2287410);
}

// XP2 pending 0x2287450
void BuildingConditionBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingCondition * buildingCondition, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287450: jmp    1f60d70 <GameCore::Definition::BuildingCondition::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x2287450);
}

} // namespace xp2::GameCore::Definition

#include "xp2/GameCore/Definition/Project_BuildingCostConsumedBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229b850
const char * Project_BuildingCostConsumedBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b850: lea    rax,[rip+0xbb74d7]        # 2e52d2e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d10e>
    0x229b857: ret
    */
    xp2::unimplemented(0x229b850);
}

// XP2 pending 0x229b890
void Project_BuildingCostConsumedBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Building * consumedBuildingReference) {
    /* XP2 assembly
    0x229b890: jmp    1f7a570 <GameCore::Definition::Project_BuildingCost::SetConsumedBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x229b890);
}

} // namespace xp2::GameCore::Definition

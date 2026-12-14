#include "xp2/GameCore/Definition/StartingBuildingBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23211b0
const char * StartingBuildingBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23211b0: lea    rax,[rip+0xb34967]        # 2e55b1e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fefe>
    0x23211b7: ret
    */
    xp2::unimplemented(0x23211b0);
}

// XP2 pending 0x23211c0
void StartingBuildingBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x23211c0: jmp    1f52070 <GameCore::Definition::StartingBuilding::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x23211c0);
}

} // namespace xp2::GameCore::Definition

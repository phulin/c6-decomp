#include "xp2/GameCore/Definition/Building_ResourceCostBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287a50
const char * Building_ResourceCostBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287a50: lea    rax,[rip+0xbbf836]        # 2e4728d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1166d>
    0x2287a57: ret
    */
    xp2::unimplemented(0x2287a50);
}

// XP2 pending 0x2287a90
void Building_ResourceCostBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_ResourceCost * building_ResourceCost, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287a90: jmp    1ea0aa0 <GameCore::Definition::Building_ResourceCost::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x2287a90);
}

} // namespace xp2::GameCore::Definition

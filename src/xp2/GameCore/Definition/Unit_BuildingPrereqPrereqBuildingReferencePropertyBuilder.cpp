#include "xp2/GameCore/Definition/Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2325760
const char * Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325760: lea    rax,[rip+0xb3351e]        # 2e58c85 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x23065>
    0x2325767: ret
    */
    xp2::unimplemented(0x2325760);
}

// XP2 pending 0x2325780
void Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Building * prereqBuildingReference) {
    /* XP2 assembly
    0x2325780: jmp    1f91290 <GameCore::Definition::Unit_BuildingPrereq::SetPrereqBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x2325780);
}

} // namespace xp2::GameCore::Definition

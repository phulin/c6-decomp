#include "xp2/GameCore/Definition/Building_XP2BuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287b40
const char * Building_XP2BuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287b40: lea    rax,[rip+0xbbf932]        # 2e47479 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11859>
    0x2287b47: ret
    */
    xp2::unimplemented(0x2287b40);
}

// XP2 pending 0x2287b80
void Building_XP2BuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_XP2 * building_XP2, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287b80: jmp    1f2e860 <GameCore::Definition::Building_XP2::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x2287b80);
}

} // namespace xp2::GameCore::Definition

#include "xp2/GameCore/Definition/Building_GreatPersonPointBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22875d0
const char * Building_GreatPersonPointBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22875d0: lea    rax,[rip+0xbbf9f3]        # 2e46fca <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x113aa>
    0x22875d7: ret
    */
    xp2::unimplemented(0x22875d0);
}

// XP2 pending 0x2287600
void Building_GreatPersonPointBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287600: jmp    1f14560 <GameCore::Definition::Building_GreatPersonPoint::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x2287600);
}

} // namespace xp2::GameCore::Definition

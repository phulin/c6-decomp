#include "xp2/GameCore/Definition/BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22874d0
const char * BuildingPrereqPrereqBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22874d0: lea    rax,[rip+0xbbf86a]        # 2e46d41 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11121>
    0x22874d7: ret
    */
    xp2::unimplemented(0x22874d0);
}

// XP2 pending 0x22874e0
void BuildingPrereqPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingPrereq * buildingPrereq, const GameCore::Definition::Building * prereqBuildingReference) {
    /* XP2 assembly
    0x22874e0: jmp    1f52ba0 <GameCore::Definition::BuildingPrereq::SetPrereqBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x22874e0);
}

} // namespace xp2::GameCore::Definition

#include "xp2/GameCore/Definition/BuildingPrereqBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287470
const char * BuildingPrereqBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287470: lea    rax,[rip+0xbbf832]        # 2e46ca9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11089>
    0x2287477: ret
    */
    xp2::unimplemented(0x2287470);
}

// XP2 pending 0x22874b0
void BuildingPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingPrereq * buildingPrereq, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x22874b0: jmp    1e3f5a0 <GameCore::Definition::BuildingPrereq::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x22874b0);
}

} // namespace xp2::GameCore::Definition

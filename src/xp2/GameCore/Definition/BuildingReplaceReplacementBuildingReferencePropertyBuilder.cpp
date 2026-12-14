#include "xp2/GameCore/Definition/BuildingReplaceReplacementBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287550
const char * BuildingReplaceReplacementBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287550: lea    rax,[rip+0xbbf92d]        # 2e46e84 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11264>
    0x2287557: ret
    */
    xp2::unimplemented(0x2287550);
}

// XP2 pending 0x2287560
void BuildingReplaceReplacementBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * replacementBuildingReference) {
    /* XP2 assembly
    0x2287560: jmp    1f5deb0 <GameCore::Definition::BuildingReplace::SetReplacementBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x2287560);
}

} // namespace xp2::GameCore::Definition

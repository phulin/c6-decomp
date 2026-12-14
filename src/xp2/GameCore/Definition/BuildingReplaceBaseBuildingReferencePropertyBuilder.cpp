#include "xp2/GameCore/Definition/BuildingReplaceBaseBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287500
const char * BuildingReplaceBaseBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287500: lea    rax,[rip+0xbbf8d8]        # 2e46ddf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x111bf>
    0x2287507: ret
    */
    xp2::unimplemented(0x2287500);
}

// XP2 pending 0x2287530
void BuildingReplaceBaseBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * baseBuildingReference) {
    /* XP2 assembly
    0x2287530: jmp    1e479d0 <GameCore::Definition::BuildingReplace::SetBaseBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x2287530);
}

} // namespace xp2::GameCore::Definition

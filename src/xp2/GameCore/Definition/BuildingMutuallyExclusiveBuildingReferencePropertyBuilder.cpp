#include "xp2/GameCore/Definition/BuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2285430
const char * BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285430: lea    rax,[rip+0xbc0c90]        # 2e460c7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x104a7>
    0x2285437: ret
    */
    xp2::unimplemented(0x2285430);
}

// XP2 pending 0x22854c0
void BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference) {
    /* XP2 assembly
    0x22854c0: jmp    1eba980 <GameCore::Definition::Building::SetMutuallyExclusiveBuildingReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>&&)@plt>
    */
    xp2::unimplemented(0x22854c0);
}

} // namespace xp2::GameCore::Definition

#include "xp2/GameCore/Definition/BuildingStartingBuildingCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2285f70
const char * BuildingStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285f70: lea    rax,[rip+0xbc0724]        # 2e4669b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10a7b>
    0x2285f77: ret
    */
    xp2::unimplemented(0x2285f70);
}

// XP2 pending 0x2286000
void BuildingStartingBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection) {
    /* XP2 assembly
    0x2286000: jmp    1e3bc90 <GameCore::Definition::Building::SetStartingBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>&&)@plt>
    */
    xp2::unimplemented(0x2286000);
}

} // namespace xp2::GameCore::Definition

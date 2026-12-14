#include "xp2/GameCore/Definition/BuildingDependentBuildingCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284a10
const char * BuildingDependentBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284a10: lea    rax,[rip+0xbc14a7]        # 2e45ebe <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1029e>
    0x2284a17: ret
    */
    xp2::unimplemented(0x2284a10);
}

// XP2 pending 0x2284a50
void BuildingDependentBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReferenceCollection && dependentBuildingCollection) {
    /* XP2 assembly
    0x2284a50: jmp    1f92430 <GameCore::Definition::Building::SetDependentBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    xp2::unimplemented(0x2284a50);
}

} // namespace xp2::GameCore::Definition

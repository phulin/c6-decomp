#include "xp2/GameCore/Definition/BuildingPrereqBuildingCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22857b0
const char * BuildingPrereqBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22857b0: lea    rax,[rip+0xbc09ab]        # 2e46162 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10542>
    0x22857b7: ret
    */
    xp2::unimplemented(0x22857b0);
}

// XP2 pending 0x22857c0
void BuildingPrereqBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection) {
    /* XP2 assembly
    0x22857c0: jmp    1f52c40 <GameCore::Definition::Building::SetPrereqBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    xp2::unimplemented(0x22857c0);
}

} // namespace xp2::GameCore::Definition

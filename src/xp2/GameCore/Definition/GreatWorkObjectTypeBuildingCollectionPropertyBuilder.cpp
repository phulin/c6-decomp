#include "xp2/GameCore/Definition/GreatWorkObjectTypeBuildingCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296880
const char * GreatWorkObjectTypeBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296880: lea    rax,[rip+0xbb7e04]        # 2e4e68b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18a6b>
    0x2296887: ret
    */
    xp2::unimplemented(0x2296880);
}

// XP2 pending 0x22968b0
void GreatWorkObjectTypeBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GreatWorkObjectType * greatWorkObjectType, GameCore::Definition::BuildingReferenceCollection && buildingCollection) {
    /* XP2 assembly
    0x22968b0: jmp    1ece7e0 <GameCore::Definition::GreatWorkObjectType::SetBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    xp2::unimplemented(0x22968b0);
}

} // namespace xp2::GameCore::Definition

#include "xp2/GameCore/Definition/TerrainImprovementCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2322850
const char * TerrainImprovementCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322850: lea    rax,[rip+0xb345b8]        # 2e56e0f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x211ef>
    0x2322857: ret
    */
    xp2::unimplemented(0x2322850);
}

// XP2 pending 0x23228e0
void TerrainImprovementCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection) {
    /* XP2 assembly
    0x23228e0: jmp    1ee8110 <GameCore::Definition::Terrain::SetImprovementCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>&&)@plt>
    */
    xp2::unimplemented(0x23228e0);
}

} // namespace xp2::GameCore::Definition

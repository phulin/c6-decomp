#include "xp2/GameCore/Definition/TerrainImprovementAdjacentTerrainCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2322820
const char * TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322820: lea    rax,[rip+0xb34545]        # 2e56d6c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2114c>
    0x2322827: ret
    */
    xp2::unimplemented(0x2322820);
}

// XP2 pending 0x2322830
void TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection) {
    /* XP2 assembly
    0x2322830: jmp    1f33a20 <GameCore::Definition::Terrain::SetImprovementAdjacentTerrainCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&&)@plt>
    */
    xp2::unimplemented(0x2322830);
}

} // namespace xp2::GameCore::Definition

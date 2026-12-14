#include "xp2/GameCore/Definition/TerrainTerrainClassesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2322bf0
const char * TerrainTerrainClassesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322bf0: lea    rax,[rip+0xb34346]        # 2e56f3d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2131d>
    0x2322bf7: ret
    */
    xp2::unimplemented(0x2322bf0);
}

// XP2 pending 0x2322c80
void TerrainTerrainClassesPropertyBuilder::AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::TerrainClassReferenceCollection && terrainClasses) {
    /* XP2 assembly
    0x2322c80: jmp    1fa89f0 <GameCore::Definition::Terrain::SetTerrainClasses(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>&&)@plt>
    */
    xp2::unimplemented(0x2322c80);
}

} // namespace xp2::GameCore::Definition

#include "xp2/GameCore/Definition/TerrainClassTerrainsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2323290
const char * TerrainClassTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323290: lea    rax,[rip+0xb33e62]        # 2e570f9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x214d9>
    0x2323297: ret
    */
    xp2::unimplemented(0x2323290);
}

// XP2 pending 0x23232a0
void TerrainClassTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::TerrainClass * terrainClass, GameCore::Definition::TerrainReferenceCollection && terrains) {
    /* XP2 assembly
    0x23232a0: jmp    1f7b060 <GameCore::Definition::TerrainClass::SetTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x23232a0);
}

} // namespace xp2::GameCore::Definition

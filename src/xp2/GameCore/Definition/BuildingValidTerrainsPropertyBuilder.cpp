#include "xp2/GameCore/Definition/BuildingValidTerrainsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2286670
const char * BuildingValidTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2286670: lea    rax,[rip+0xbc02e6]        # 2e4695d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10d3d>
    0x2286677: ret
    */
    xp2::unimplemented(0x2286670);
}

// XP2 pending 0x22866b0
void BuildingValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x22866b0: jmp    1edaac0 <GameCore::Definition::Building::SetValidTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x22866b0);
}

} // namespace xp2::GameCore::Definition

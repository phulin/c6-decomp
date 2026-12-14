#include "xp2/GameCore/Definition/FeatureNotAdjacentTerrainsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2293140
const char * FeatureNotAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293140: lea    rax,[rip+0xbb93c5]        # 2e4c50c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x168ec>
    0x2293147: ret
    */
    xp2::unimplemented(0x2293140);
}

// XP2 pending 0x2293150
void FeatureNotAdjacentTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains) {
    /* XP2 assembly
    0x2293150: jmp    1e43210 <GameCore::Definition::Feature::SetNotAdjacentTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x2293150);
}

} // namespace xp2::GameCore::Definition

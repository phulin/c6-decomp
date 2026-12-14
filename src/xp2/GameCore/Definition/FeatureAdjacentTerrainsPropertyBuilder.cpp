#include "xp2/GameCore/Definition/FeatureAdjacentTerrainsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2292a10
const char * FeatureAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2292a10: lea    rax,[rip+0xbb98f5]        # 2e4c30c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x166ec>
    0x2292a17: ret
    */
    xp2::unimplemented(0x2292a10);
}

// XP2 pending 0x2292a20
void FeatureAdjacentTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && adjacentTerrains) {
    /* XP2 assembly
    0x2292a20: jmp    1e410e0 <GameCore::Definition::Feature::SetAdjacentTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x2292a20);
}

} // namespace xp2::GameCore::Definition

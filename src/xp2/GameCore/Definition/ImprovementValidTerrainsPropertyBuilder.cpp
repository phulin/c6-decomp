#include "xp2/GameCore/Definition/ImprovementValidTerrainsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298600
const char * ImprovementValidTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298600: lea    rax,[rip+0xbb6fe0]        # 2e4f5e7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x199c7>
    0x2298607: ret
    */
    xp2::unimplemented(0x2298600);
}

// XP2 pending 0x2298610
void ImprovementValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x2298610: jmp    1f628e0 <GameCore::Definition::Improvement::SetValidTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x2298610);
}

} // namespace xp2::GameCore::Definition

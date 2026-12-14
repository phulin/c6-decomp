#include "xp2/GameCore/Definition/FeatureValidTerrainsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2293580
const char * FeatureValidTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293580: lea    rax,[rip+0xbb92fc]        # 2e4c883 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16c63>
    0x2293587: ret
    */
    xp2::unimplemented(0x2293580);
}

// XP2 pending 0x2293590
void FeatureValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x2293590: jmp    1f40140 <GameCore::Definition::Feature::SetValidTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x2293590);
}

} // namespace xp2::GameCore::Definition

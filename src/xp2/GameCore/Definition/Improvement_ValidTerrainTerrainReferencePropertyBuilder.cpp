#include "xp2/GameCore/Definition/Improvement_ValidTerrainTerrainReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298f90
const char * Improvement_ValidTerrainTerrainReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298f90: lea    rax,[rip+0xbb77a5]        # 2e5073c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ab1c>
    0x2298f97: ret
    */
    xp2::unimplemented(0x2298f90);
}

// XP2 pending 0x2298fa0
void Improvement_ValidTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x2298fa0: jmp    1e2cb80 <GameCore::Definition::Improvement_ValidTerrain::SetTerrainReference(GameCore::Definition::Terrain const*)@plt>
    */
    xp2::unimplemented(0x2298fa0);
}

} // namespace xp2::GameCore::Definition

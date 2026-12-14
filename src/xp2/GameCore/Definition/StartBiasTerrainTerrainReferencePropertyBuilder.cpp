#include "xp2/GameCore/Definition/StartBiasTerrainTerrainReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321090
const char * StartBiasTerrainTerrainReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321090: lea    rax,[rip+0xb34701]        # 2e55798 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fb78>
    0x2321097: ret
    */
    xp2::unimplemented(0x2321090);
}

// XP2 pending 0x23210a0
void StartBiasTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x23210a0: jmp    1dfe6b0 <GameCore::Definition::StartBiasTerrain::SetTerrainReference(GameCore::Definition::Terrain const*)@plt>
    */
    xp2::unimplemented(0x23210a0);
}

} // namespace xp2::GameCore::Definition

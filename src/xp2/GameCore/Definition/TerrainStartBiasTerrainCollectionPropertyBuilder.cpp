#include "xp2/GameCore/Definition/TerrainStartBiasTerrainCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2322bc0
const char * TerrainStartBiasTerrainCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322bc0: lea    rax,[rip+0xb342e3]        # 2e56eaa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2128a>
    0x2322bc7: ret
    */
    xp2::unimplemented(0x2322bc0);
}

// XP2 pending 0x2322bd0
void TerrainStartBiasTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    /* XP2 assembly
    0x2322bd0: jmp    1e9fa30 <GameCore::Definition::Terrain::SetStartBiasTerrainCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>&&)@plt>
    */
    xp2::unimplemented(0x2322bd0);
}

} // namespace xp2::GameCore::Definition

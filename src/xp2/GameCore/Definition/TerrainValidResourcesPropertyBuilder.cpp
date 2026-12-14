#include "xp2/GameCore/Definition/TerrainValidResourcesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2322f70
const char * TerrainValidResourcesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322f70: lea    rax,[rip+0xb340aa]        # 2e57021 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21401>
    0x2322f77: ret
    */
    xp2::unimplemented(0x2322f70);
}

// XP2 pending 0x2322fb0
void TerrainValidResourcesPropertyBuilder::AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::ResourceReferenceCollection && validResources) {
    /* XP2 assembly
    0x2322fb0: jmp    1f44f10 <GameCore::Definition::Terrain::SetValidResources(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>&&)@plt>
    */
    xp2::unimplemented(0x2322fb0);
}

} // namespace xp2::GameCore::Definition

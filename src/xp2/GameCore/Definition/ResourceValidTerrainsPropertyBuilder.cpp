#include "xp2/GameCore/Definition/ResourceValidTerrainsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23200c0
const char * ResourceValidTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23200c0: lea    rax,[rip+0xb346b0]        # 2e54777 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1eb57>
    0x23200c7: ret
    */
    xp2::unimplemented(0x23200c0);
}

// XP2 pending 0x23200d0
void ResourceValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x23200d0: jmp    1f96770 <GameCore::Definition::Resource::SetValidTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x23200d0);
}

} // namespace xp2::GameCore::Definition

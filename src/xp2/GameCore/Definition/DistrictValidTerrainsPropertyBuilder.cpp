#include "xp2/GameCore/Definition/DistrictValidTerrainsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228f960
const char * DistrictValidTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228f960: lea    rax,[rip+0xbbb2ed]        # 2e4ac54 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15034>
    0x228f967: ret
    */
    xp2::unimplemented(0x228f960);
}

// XP2 pending 0x228f970
void DistrictValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x228f970: jmp    1f5f9f0 <GameCore::Definition::District::SetValidTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x228f970);
}

} // namespace xp2::GameCore::Definition

#include "xp2/GameCore/Definition/YieldTerrainChange_RefsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23258a0
const char * YieldTerrainChange_RefsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23258a0: lea    rax,[rip+0xb3376d]        # 2e59014 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x233f4>
    0x23258a7: ret
    */
    xp2::unimplemented(0x23258a0);
}

// XP2 pending 0x2325930
void YieldTerrainChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs) {
    /* XP2 assembly
    0x2325930: jmp    1e8ff90 <GameCore::Definition::Yield::SetTerrainChange_Refs(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>&&)@plt>
    */
    xp2::unimplemented(0x2325930);
}

} // namespace xp2::GameCore::Definition

#include "xp2/GameCore/Definition/Adjacency_YieldChangeTerrainReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282150
const char * Adjacency_YieldChangeTerrainReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282150: lea    rax,[rip+0xbc1f13]        # 2e4406a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe44a>
    0x2282157: ret
    */
    xp2::unimplemented(0x2282150);
}

// XP2 pending 0x22821b0
void Adjacency_YieldChangeTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x22821b0: jmp    1e84260 <GameCore::Definition::Adjacency_YieldChange::SetTerrainReference(GameCore::Definition::Terrain const*)@plt>
    */
    xp2::unimplemented(0x22821b0);
}

} // namespace xp2::GameCore::Definition

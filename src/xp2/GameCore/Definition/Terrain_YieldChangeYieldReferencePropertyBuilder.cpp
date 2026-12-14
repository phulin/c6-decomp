#include "xp2/GameCore/Definition/Terrain_YieldChangeYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23232c0
const char * Terrain_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23232c0: lea    rax,[rip+0xb33f16]        # 2e571dd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x215bd>
    0x23232c7: ret
    */
    xp2::unimplemented(0x23232c0);
}

// XP2 pending 0x23232e0
void Terrain_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Terrain_YieldChange * terrain_YieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x23232e0: jmp    1e200b0 <GameCore::Definition::Terrain_YieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x23232e0);
}

} // namespace xp2::GameCore::Definition

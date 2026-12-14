#include "xp2/GameCore/Definition/Adjacency_YieldChangeYieldTypeReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22821e0
const char * Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22821e0: lea    rax,[rip+0xbc1f27]        # 2e4410e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe4ee>
    0x22821e7: ret
    */
    xp2::unimplemented(0x22821e0);
}

// XP2 pending 0x22821f0
void Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Yield * yieldTypeReference) {
    /* XP2 assembly
    0x22821f0: jmp    1f60840 <GameCore::Definition::Adjacency_YieldChange::SetYieldTypeReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x22821f0);
}

} // namespace xp2::GameCore::Definition

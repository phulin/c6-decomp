#include "xp2/GameCore/Definition/Adjacency_YieldChangePrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22820f0
const char * Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22820f0: lea    rax,[rip+0xbc1e31]        # 2e43f28 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe308>
    0x22820f7: ret
    */
    xp2::unimplemented(0x22820f0);
}

// XP2 pending 0x2282100
void Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2282100: jmp    1e16800 <GameCore::Definition::Adjacency_YieldChange::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2282100);
}

} // namespace xp2::GameCore::Definition

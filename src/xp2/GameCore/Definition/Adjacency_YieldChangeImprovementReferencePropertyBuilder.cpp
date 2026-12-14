#include "xp2/GameCore/Definition/Adjacency_YieldChangeImprovementReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282000
const char * Adjacency_YieldChangeImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282000: lea    rax,[rip+0xbc1d2b]        # 2e43d32 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe112>
    0x2282007: ret
    */
    xp2::unimplemented(0x2282000);
}

// XP2 pending 0x2282060
void Adjacency_YieldChangeImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2282060: jmp    1f80e80 <GameCore::Definition::Adjacency_YieldChange::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    xp2::unimplemented(0x2282060);
}

} // namespace xp2::GameCore::Definition

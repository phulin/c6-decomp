#include "xp2/GameCore/Definition/Adjacency_YieldChangeFeatureReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2281f70
const char * Adjacency_YieldChangeFeatureReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2281f70: lea    rax,[rip+0xbc1d17]        # 2e43c8e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe06e>
    0x2281f77: ret
    */
    xp2::unimplemented(0x2281f70);
}

// XP2 pending 0x2281fd0
void Adjacency_YieldChangeFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2281fd0: jmp    1f36b80 <GameCore::Definition::Adjacency_YieldChange::SetFeatureReference(GameCore::Definition::Feature const*)@plt>
    */
    xp2::unimplemented(0x2281fd0);
}

} // namespace xp2::GameCore::Definition

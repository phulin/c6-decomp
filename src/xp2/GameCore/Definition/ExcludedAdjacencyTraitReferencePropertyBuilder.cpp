#include "xp2/GameCore/Definition/ExcludedAdjacencyTraitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22927f0
const char * ExcludedAdjacencyTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22927f0: lea    rax,[rip+0xbb96b5]        # 2e4beac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1628c>
    0x22927f7: ret
    */
    xp2::unimplemented(0x22927f0);
}

// XP2 pending 0x2292830
void ExcludedAdjacencyTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedAdjacency * excludedAdjacency, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2292830: jmp    1edaf60 <GameCore::Definition::ExcludedAdjacency::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    xp2::unimplemented(0x2292830);
}

} // namespace xp2::GameCore::Definition

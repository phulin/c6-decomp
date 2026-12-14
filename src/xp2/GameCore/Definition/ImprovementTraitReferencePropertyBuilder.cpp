#include "xp2/GameCore/Definition/ImprovementTraitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22977a0
const char * ImprovementTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22977a0: lea    rax,[rip+0xbb7a1c]        # 2e4f1c3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x195a3>
    0x22977a7: ret
    */
    xp2::unimplemented(0x22977a0);
}

// XP2 pending 0x22977b0
void ImprovementTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x22977b0: jmp    1e4ced0 <GameCore::Definition::Improvement::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    xp2::unimplemented(0x22977b0);
}

} // namespace xp2::GameCore::Definition

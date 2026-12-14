#include "xp2/GameCore/Definition/Improvement_BonusYieldChangeImprovementReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298a30
const char * Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298a30: lea    rax,[rip+0xbb6e78]        # 2e4f8af <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19c8f>
    0x2298a37: ret
    */
    xp2::unimplemented(0x2298a30);
}

// XP2 pending 0x2298a60
void Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298a60: jmp    1f0a3d0 <GameCore::Definition::Improvement_BonusYieldChange::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    xp2::unimplemented(0x2298a60);
}

} // namespace xp2::GameCore::Definition

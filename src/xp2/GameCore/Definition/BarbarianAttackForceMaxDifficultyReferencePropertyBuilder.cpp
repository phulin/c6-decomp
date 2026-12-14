#include "xp2/GameCore/Definition/BarbarianAttackForceMaxDifficultyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22832e0
const char * BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22832e0: lea    rax,[rip+0xbc17b3]        # 2e44a9a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xee7a>
    0x22832e7: ret
    */
    xp2::unimplemented(0x22832e0);
}

// XP2 pending 0x2283320
void BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * maxDifficultyReference) {
    /* XP2 assembly
    0x2283320: jmp    1e0d3e0 <GameCore::Definition::BarbarianAttackForce::SetMaxDifficultyReference(GameCore::Definition::Difficulty const*)@plt>
    */
    xp2::unimplemented(0x2283320);
}

} // namespace xp2::GameCore::Definition

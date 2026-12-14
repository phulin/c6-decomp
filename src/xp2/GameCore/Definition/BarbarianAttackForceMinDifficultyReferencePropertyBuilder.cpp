#include "xp2/GameCore/Definition/BarbarianAttackForceMinDifficultyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2283340
const char * BarbarianAttackForceMinDifficultyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2283340: lea    rax,[rip+0xbc1801]        # 2e44b48 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xef28>
    0x2283347: ret
    */
    xp2::unimplemented(0x2283340);
}

// XP2 pending 0x2283350
void BarbarianAttackForceMinDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * minDifficultyReference) {
    /* XP2 assembly
    0x2283350: jmp    1e08b80 <GameCore::Definition::BarbarianAttackForce::SetMinDifficultyReference(GameCore::Definition::Difficulty const*)@plt>
    */
    xp2::unimplemented(0x2283350);
}

} // namespace xp2::GameCore::Definition

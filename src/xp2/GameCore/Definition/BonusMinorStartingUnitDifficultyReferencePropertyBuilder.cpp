#include "xp2/GameCore/Definition/BonusMinorStartingUnitDifficultyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284110
const char * BonusMinorStartingUnitDifficultyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284110: lea    rax,[rip+0xbc114b]        # 2e45262 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf642>
    0x2284117: ret
    */
    xp2::unimplemented(0x2284110);
}

// XP2 pending 0x2284150
void BonusMinorStartingUnitDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference) {
    /* XP2 assembly
    0x2284150: jmp    1eb0a20 <GameCore::Definition::BonusMinorStartingUnit::SetDifficultyReference(GameCore::Definition::Difficulty const*)@plt>
    */
    xp2::unimplemented(0x2284150);
}

} // namespace xp2::GameCore::Definition

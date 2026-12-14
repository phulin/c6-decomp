#include "xp2/GameCore/Definition/MajorStartingUnitDifficultyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22997d0
const char * MajorStartingUnitDifficultyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22997d0: lea    rax,[rip+0xbb74e5]        # 2e50cbc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b09c>
    0x22997d7: ret
    */
    xp2::unimplemented(0x22997d0);
}

// XP2 pending 0x2299800
void MajorStartingUnitDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference) {
    /* XP2 assembly
    0x2299800: jmp    1eecca0 <GameCore::Definition::MajorStartingUnit::SetDifficultyReference(GameCore::Definition::Difficulty const*)@plt>
    */
    xp2::unimplemented(0x2299800);
}

} // namespace xp2::GameCore::Definition

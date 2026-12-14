#include "xp2/GameCore/Definition/TurnPhaseInactiveSegmentPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2323830
const char * TurnPhaseInactiveSegmentPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323830: lea    rax,[rip+0xb33ca3]        # 2e574da <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x218ba>
    0x2323837: ret
    */
    xp2::unimplemented(0x2323830);
}

// XP2 pending 0x2323840
void TurnPhaseInactiveSegmentPropertyBuilder::AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * inactiveSegment) {
    /* XP2 assembly
    0x2323840: jmp    1e75ca0 <GameCore::Definition::TurnPhase::SetInactiveSegment(GameCore::Definition::TurnSegment const*)@plt>
    */
    xp2::unimplemented(0x2323840);
}

} // namespace xp2::GameCore::Definition

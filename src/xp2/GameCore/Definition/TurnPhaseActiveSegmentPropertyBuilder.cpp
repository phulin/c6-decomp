#include "xp2/GameCore/Definition/TurnPhaseActiveSegmentPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2323790
const char * TurnPhaseActiveSegmentPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323790: lea    rax,[rip+0xb33ca1]        # 2e57438 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21818>
    0x2323797: ret
    */
    xp2::unimplemented(0x2323790);
}

// XP2 pending 0x2323800
void TurnPhaseActiveSegmentPropertyBuilder::AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * activeSegment) {
    /* XP2 assembly
    0x2323800: jmp    1fa4570 <GameCore::Definition::TurnPhase::SetActiveSegment(GameCore::Definition::TurnSegment const*)@plt>
    */
    xp2::unimplemented(0x2323800);
}

} // namespace xp2::GameCore::Definition

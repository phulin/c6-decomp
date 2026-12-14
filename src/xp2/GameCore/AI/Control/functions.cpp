#include "xp2/GameCore/AI/Control/functions.hpp"

namespace xp2::GameCore::AI::Control {

// XP2 pending 0x1fc94a0
void SetStartTurnTime() {
    /* XP2 assembly
    0x1fc94a0: lea    rdi,[rip+0x1c37449]        # 3c008f0 <GameCore::AI::Control::g_TurnTimer>
    0x1fc94a7: jmp    1eac480 <Platform::SimpleTimer::Reset()@plt>
    */
    xp2::unimplemented(0x1fc94a0);
}

} // namespace xp2::GameCore::AI::Control

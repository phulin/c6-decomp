#include "xp2/GameEffects/AttachModifierResult.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x241bd50
AttachModifierResult::~AttachModifierResult() {
    /* XP2 assembly
    0x241bd50: add    rdi,0x8
    0x241bd54: jmp    1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x241bd50);
}

} // namespace xp2::GameEffects

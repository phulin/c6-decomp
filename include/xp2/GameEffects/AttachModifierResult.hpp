#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class AttachModifierResult {
public:
    // XP2 declaration 0x241bd50
    ~AttachModifierResult();
private:
    GameEffects::AttachModifierResultCode Code;  // 0x0
    GameEffects::ModifierReference Modifier;  // 0x8
};

} // namespace xp2::GameEffects

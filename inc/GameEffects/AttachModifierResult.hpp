#pragma once

#include "Libraries.hpp"

#include "GameEffects/AttachModifierResultCode.hpp"
#include "GameEffects/ModifierReference.hpp"

namespace GameEffects {

struct AttachModifierResult {
    GameEffects::AttachModifierResultCode Code;
    GameEffects::ModifierReference Modifier;
    // XP2 declaration 0x2331590
    AttachModifierResult(GameEffects::AttachModifierResultCode code);
    // XP2 declaration 0x23315a0
    AttachModifierResult(GameEffects::AttachModifierResultCode code, GameEffects::ModifierReference reference);
};

} // namespace GameEffects

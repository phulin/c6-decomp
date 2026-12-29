#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"

namespace GameEffects {

// Linux XP2 RVA 0x2331590
AttachModifierResult::AttachModifierResult(AttachModifierResultCode code) : Code(code) {}

// Linux XP2 RVA 0x23315a0
AttachModifierResult::AttachModifierResult(AttachModifierResultCode code, ModifierReference reference)
    : Code(code), Modifier(reference) {}

} // namespace GameEffects

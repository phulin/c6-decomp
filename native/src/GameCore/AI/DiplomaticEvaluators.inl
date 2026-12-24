#pragma once

#include "GameCore/AI/Diplomatic.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20a09a0
// Keep the weak XP2 entry point even when the alliance support caller is absent.
[[gnu::used]] inline GameCore::AI::ActionEvalVector& Diplomatic::EditDiploActionEvaluators() {
    return m_diploActionEvaluator.edit();
}

} // namespace GameCore::AI

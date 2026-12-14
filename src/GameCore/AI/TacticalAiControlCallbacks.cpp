#include "GameCore/AI/TacticalAiControlCallbacks.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2195b40
TacticalAiControlCallbacks::TacticalAiControlCallbacks(GameCore::AI::Tactical * ai) {
    m_parent = ai;
}

} // namespace GameCore::AI

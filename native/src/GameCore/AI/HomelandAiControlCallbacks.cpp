#include "GameCore/AI/HomelandAiControlCallbacks.hpp"
#include "GameCore/AI/Homeland.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2134bd0
HomelandAiControlCallbacks::HomelandAiControlCallbacks(GameCore::AI::Homeland * ai)
    : m_parent(ai) {}

} // namespace GameCore::AI

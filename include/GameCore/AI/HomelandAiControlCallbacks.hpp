#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"

namespace GameCore::AI {

class HomelandAiControlCallbacks : public GameCore::AI::Control::Callbacks {
public:
    // XP2 declaration 0x2134bd0
    HomelandAiControlCallbacks(GameCore::AI::Homeland * ai);
private:
    GameCore::AI::Homeland * m_parent;  // 0x8
};

} // namespace GameCore::AI

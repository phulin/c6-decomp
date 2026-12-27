#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Homeland; }

#include "GameCore/AI/Control/Callbacks.hpp"

namespace GameCore::AI {

class HomelandAiControlCallbacks : public GameCore::AI::Control::Callbacks {
    GameCore::AI::Homeland * m_parent;
public:
    // XP2 declaration 0x2134bd0
    HomelandAiControlCallbacks(GameCore::AI::Homeland * ai);
};

} // namespace GameCore::AI

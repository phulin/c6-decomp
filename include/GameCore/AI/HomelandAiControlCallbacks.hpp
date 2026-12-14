#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"

namespace GameCore::AI {

class HomelandAiControlCallbacks : public GameCore::AI::Control::Callbacks {
public:
    HomelandAiControlCallbacks(GameCore::AI::Homeland * ai);
private:
    GameCore::AI::Homeland * m_parent;  // 0x8
};

} // namespace GameCore::AI

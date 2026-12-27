#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Tactical; }

#include "GameCore/AI/Control/Callbacks.hpp"

namespace GameCore::AI {

class TacticalAiControlCallbacks : public GameCore::AI::Control::Callbacks {
    GameCore::AI::Tactical * m_parent;
public:
    // XP2 declaration 0x2195b40
    TacticalAiControlCallbacks(GameCore::AI::Tactical * ai);
};

} // namespace GameCore::AI

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/Control/Callbacks.hpp"

namespace xp2::GameCore::AI {

class TacticalAiControlCallbacks : public GameCore::AI::Control::Callbacks {
public:
    // XP2 declaration 0x2195b40
    TacticalAiControlCallbacks(GameCore::AI::Tactical * ai);
private:
    GameCore::AI::Tactical * m_parent;  // 0x8
};

} // namespace xp2::GameCore::AI

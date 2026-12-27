#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticTriggeredTransition; }

#include "GameCore/AI/DiplomaticTriggers.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::AI {

class TriggeredTransition {
public:
    ::String::Basic m_nextStateName;
    int m_nextStateIndex;
    GameCore::AI::DiplomaticTriggers m_trigger;
    // XP2 declaration 0x2095c20
    TriggeredTransition();
    // XP2 declaration 0x2095c40
    void Initialize(const GameCore::Definition::DiplomaticTriggeredTransition * trigger);
    // XP2 declaration 0x2096fc0
    int Next() const;
    // XP2 declaration 0x2096fb0
    GameCore::AI::DiplomaticTriggers Trigger() const;
};

} // namespace GameCore::AI

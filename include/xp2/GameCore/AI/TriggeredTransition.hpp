#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class TriggeredTransition {
public:
    // XP2 declaration 0x2095c20
    TriggeredTransition();
    // XP2 declaration 0x2095c40
    void Initialize(const GameCore::Definition::DiplomaticTriggeredTransition * trigger);
    // XP2 declaration 0x2096fb0
    GameCore::AI::DiplomaticTriggers Trigger() const;
    // XP2 declaration 0x2096fc0
    int Next() const;
    // XP2 declaration 0x2098be0
    ~TriggeredTransition();
    // XP2 declaration 0x2098c60
    GameCore::AI::TriggeredTransition & operator=(const GameCore::AI::TriggeredTransition &);
    // XP2 declaration 0x2098d80
    TriggeredTransition(const GameCore::AI::TriggeredTransition &);
    // XP2 declaration 0x209a3a0
    GameCore::AI::TriggeredTransition & operator=(GameCore::AI::TriggeredTransition &&);
    // XP2 declaration 0x209a470
    TriggeredTransition(GameCore::AI::TriggeredTransition &&);
private:
    String::Basic m_nextStateName;  // 0x0
    int m_nextStateIndex;  // 0x8
    GameCore::AI::DiplomaticTriggers m_trigger;  // 0xc
};

} // namespace xp2::GameCore::AI

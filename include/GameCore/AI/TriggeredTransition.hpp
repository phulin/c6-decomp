#pragma once

#include "XP2/Types.hpp"
#include "Serialization/DiplomaticStream.hpp"

namespace GameCore::AI {

class TriggeredTransition {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const TriggeredTransition&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, TriggeredTransition&);
public:
    TriggeredTransition();
    void Initialize(const GameCore::Definition::DiplomaticTriggeredTransition * trigger);
    GameCore::AI::DiplomaticTriggers Trigger() const;
    int Next() const;
    ~TriggeredTransition();
    GameCore::AI::TriggeredTransition & operator=(const GameCore::AI::TriggeredTransition &);
    TriggeredTransition(const GameCore::AI::TriggeredTransition &);
    GameCore::AI::TriggeredTransition & operator=(GameCore::AI::TriggeredTransition &&);
    TriggeredTransition(GameCore::AI::TriggeredTransition &&);
private:
    String::Basic m_nextStateName;  // 0x0
    int m_nextStateIndex = -1;  // 0x8
    GameCore::AI::DiplomaticTriggers m_trigger{-1};  // 0xc
};

} // namespace GameCore::AI

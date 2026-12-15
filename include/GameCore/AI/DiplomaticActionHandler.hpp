#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "Serialization/DiplomaticStream.hpp"

#include "FixedPointT.hpp"
#include <EASTL/vector.h>

namespace GameCore::AI {

class DiplomaticActionHandler {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const DiplomaticActionHandler&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, DiplomaticActionHandler&);
public:
    class DesirabilityEvaluator;
    bool IsInitialized() const;
    GameCore::PlayerTypes GetOpponent() const;
    void ClearAction(GameCore::AI::DiplomaticActions action);
    void Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x2084330
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    DiplomaticActionHandler();
    ~DiplomaticActionHandler();
    // XP2 declaration 0x20858e0
    DiplomaticActionHandler(GameCore::AI::DiplomaticActionHandler && rhs);
    // XP2 declaration 0x2085990
    GameCore::AI::DiplomaticActionHandler & operator=(GameCore::AI::DiplomaticActionHandler && rhs);
    void Uninitialize();
    void Execute(const uint32_t nThreadID);
    void ChangeDesirability(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value);
    void ChangeCost(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value);
    GameCore::FixedPoint Desirability(GameCore::AI::DiplomaticActions action, int * dealInfo, unsigned int * secondParam, GameCore::AI::DealDirection direction) const;
    GameCore::FixedPoint Cost(GameCore::AI::DiplomaticActions action, int * dealInfo, unsigned int * secondParam, GameCore::AI::DealDirection direction) const;
    // XP2 declaration 0x2086280
    bool IsReady(GameCore::AI::DiplomaticActions action, bool isPrepped) const;
    // XP2 declaration 0x20862f0
    void PrepareForAction(GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x2086330
    void TakeAction(GameCore::AI::DiplomaticActions action);
    GameCore::FixedPoint GetWarValue() const;
    GameCore::FixedPoint GetWarCost() const;
    GameCore::FixedPoint GetAllianceValue() const;
private:
    friend struct Diplomatic;
    friend struct DiplomaticContactTest;
    bool m_isInitialized;  // 0x0
    GameCore::AI::DiplomaticActionEvaluators * m_evaluators;  // 0x8
    GameCore::PlayerTypes m_owner;  // 0x10
    GameCore::PlayerTypes m_opponent;  // 0x14
    GameCore::FixedPoint m_allianceValue;  // 0x18
    GameCore::FixedPoint m_warValue;  // 0x1c
    GameCore::FixedPoint m_warValuePenalties;  // 0x20
    eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator> m_desirabilityEvaluators;  // 0x28
    eastl::vector<FixedPointT<8>> m_desirability;  // 0x48
    eastl::vector<FixedPointT<8>> m_cost;  // 0x68
};

class DiplomaticActionHandler::DesirabilityEvaluator {
public:
    void Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action);
    void Evaluate();
    DesirabilityEvaluator();
private:
    GameCore::AI::DiplomaticActionHandler * m_parent;  // 0x0
    GameCore::AI::DiplomaticActions m_action;  // 0x8
};

} // namespace GameCore::AI

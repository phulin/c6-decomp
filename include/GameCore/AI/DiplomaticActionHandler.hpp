#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class DiplomaticActionHandler {
public:
    class DesirabilityEvaluator;
    // XP2 declaration 0x206d990
    bool IsInitialized() const;
    // XP2 declaration 0x206de30
    GameCore::PlayerTypes GetOpponent() const;
    // XP2 declaration 0x206f960
    void ClearAction(GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x20840e0
    void Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent);
    // XP2 declaration 0x2084330
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2085820
    DiplomaticActionHandler();
    // XP2 declaration 0x20858b0
    ~DiplomaticActionHandler();
    // XP2 declaration 0x20858e0
    DiplomaticActionHandler(GameCore::AI::DiplomaticActionHandler && rhs);
    // XP2 declaration 0x2085990
    GameCore::AI::DiplomaticActionHandler & operator=(GameCore::AI::DiplomaticActionHandler && rhs);
    // XP2 declaration 0x2085ab0
    void Uninitialize();
    // XP2 declaration 0x2085ad0
    void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x2085cc0
    void ChangeDesirability(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value);
    // XP2 declaration 0x2085ec0
    void ChangeCost(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value);
    // XP2 declaration 0x20860c0
    GameCore::FixedPoint Desirability(GameCore::AI::DiplomaticActions action, int * dealInfo, unsigned int * secondParam, GameCore::AI::DealDirection direction) const;
    // XP2 declaration 0x20861a0
    GameCore::FixedPoint Cost(GameCore::AI::DiplomaticActions action, int * dealInfo, unsigned int * secondParam, GameCore::AI::DealDirection direction) const;
    // XP2 declaration 0x2086280
    bool IsReady(GameCore::AI::DiplomaticActions action, bool isPrepped) const;
    // XP2 declaration 0x20862f0
    void PrepareForAction(GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x2086330
    void TakeAction(GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x208e8f0
    GameCore::FixedPoint GetWarValue() const;
    // XP2 declaration 0x208e910
    GameCore::FixedPoint GetWarCost() const;
    // XP2 declaration 0x208eb90
    GameCore::FixedPoint GetAllianceValue() const;
private:
    bool m_isInitialized;  // 0x0
    GameCore::AI::DiplomaticActionEvaluators * m_evaluators;  // 0x8
    GameCore::PlayerTypes m_owner;  // 0x10
    GameCore::PlayerTypes m_opponent;  // 0x14
    GameCore::FixedPoint m_allianceValue;  // 0x18
    GameCore::FixedPoint m_warValue;  // 0x1c
    GameCore::FixedPoint m_warValuePenalties;  // 0x20
    xp2::Type<"eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>"> m_desirabilityEvaluators;  // 0x28
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_desirability;  // 0x48
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_cost;  // 0x68
};

class DiplomaticActionHandler::DesirabilityEvaluator {
public:
    // XP2 declaration 0x2085aa0
    void Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action);
    // XP2 declaration 0x2085c00
    void Evaluate();
    // XP2 declaration 0x2086370
    DesirabilityEvaluator();
private:
    GameCore::AI::DiplomaticActionHandler * m_parent;  // 0x0
    GameCore::AI::DiplomaticActions m_action;  // 0x8
};

} // namespace GameCore::AI

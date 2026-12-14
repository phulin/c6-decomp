#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

// Native base: public Platform::Job
class VictoryStrategy {
public:
    // XP2 declaration 0x21279a0
    void BeginTurn();
    // XP2 declaration 0x2127c80
    GameCore::FixedPoint PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const;
    // XP2 declaration 0x2127f40
    GameCore::FixedPoint YieldBonus(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x21309b0
    GameCore::AI::VictoryStrategy & operator=(const GameCore::AI::VictoryStrategy &);
private:
    // XP2 declaration 0x21d8390
    void InitializeLists(const GameCore::Player::Instance * player);
public:
    // XP2 declaration 0x21d8620
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x21d87b0
    VictoryStrategy();
    // XP2 declaration 0x21d8900
    // XP2 declaration 0x21d8980
    virtual ~VictoryStrategy();
    // XP2 declaration 0x21d89a0
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x21d89f0
    void InitializePostLoad();
private:
    // XP2 declaration 0x21d8a70
    void StartStrategy(const GameCore::Definition::Strategy & strategy, bool signalStart);
public:
    // XP2 declaration 0x21d8f90
    void Uninitialize();
    // XP2 declaration 0x21d8fd0
    void DoTurnActivate();
private:
    // XP2 declaration 0x21d9210
    void EndStrategy(const GameCore::Definition::Strategy & strategy, bool signalEnd);
    // XP2 declaration 0x21d9740
    void LogVictories(bool startedExclusive) const;
public:
    // XP2 declaration 0x21d9960
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x21d9e40
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x21d9ea0
    bool IsPursuingStrategy(int iStrategyIndex) const;
private:
    xp2::Type<"const int"> AI_VICTORY_STRATEGIES;
    xp2::Type<"const int"> MIN_TIME_IN_STRATEGY;
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_player;  // 0x28
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_pursuingStrategies;  // 0x30
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_forbiddenStrategies;  // 0x48
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_mustChangeState;  // 0x60
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_meetsExclusiveCondition;  // 0x78
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_nextTurnChangeAllowed;  // 0x90
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_extraStrategyConditions;  // 0xa8
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_pseudoYieldPriorities;  // 0xc0
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_yieldPriorities;  // 0xd8
    bool m_isDone;  // 0xf0
};

} // namespace GameCore::AI

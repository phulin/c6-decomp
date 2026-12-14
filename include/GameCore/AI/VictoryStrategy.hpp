#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/ParentPtr.hpp"
#include "FixedPointT.hpp"
#include "Platform/Job.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

class VictoryStrategy : public Platform::Job {
public:
    // XP2 declaration 0x21279a0
    void BeginTurn();
    FixedPointT<8> PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const;
    FixedPointT<8> YieldBonus(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x21309b0
    GameCore::AI::VictoryStrategy & operator=(const GameCore::AI::VictoryStrategy &);
private:
    // XP2 declaration 0x21d8390
    void InitializeLists(const GameCore::Player::Instance * player);
public:
    // XP2 declaration 0x21d8620
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    auto& yieldPriorities() { return m_yieldPriorities; }
    auto& pseudoYieldPriorities() { return m_pseudoYieldPriorities; }
    VictoryStrategy();
    ~VictoryStrategy() override;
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
    void Execute(const uint32_t nThreadID) override;
    // XP2 declaration 0x21d9e40
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x21d9ea0
    bool IsPursuingStrategy(int iStrategyIndex) const;
private:
    friend struct StrategicLifetimeTest;
    static const int AI_VICTORY_STRATEGIES = 499488128;
    static const int MIN_TIME_IN_STRATEGY = 20;
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;  // 0x28
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> m_pursuingStrategies;  // 0x30
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> m_forbiddenStrategies;  // 0x48
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> m_mustChangeState;  // 0x60
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> m_meetsExclusiveCondition;  // 0x78
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> m_nextTurnChangeAllowed;  // 0x90
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> m_extraStrategyConditions;  // 0xa8
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>> m_pseudoYieldPriorities;  // 0xc0
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>> m_yieldPriorities;  // 0xd8
    bool m_isDone;  // 0xf0
};

} // namespace GameCore::AI

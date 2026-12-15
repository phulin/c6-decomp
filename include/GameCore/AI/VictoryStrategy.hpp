#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/ParentPtr.hpp"
#include "FixedPointT.hpp"
#include "Platform/Job.hpp"
#include "Types/Vector.hpp"

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::VictoryStrategy&);
IStream& operator>>(IStream&, GameCore::AI::VictoryStrategy&);
} // namespace Serialization

namespace GameCore::AI {

class VictoryStrategy : public Platform::Job {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const VictoryStrategy&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, VictoryStrategy&);
public:
    void BeginTurn();
    FixedPointT<8> PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const;
    FixedPointT<8> YieldBonus(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x21309b0
    GameCore::AI::VictoryStrategy & operator=(const GameCore::AI::VictoryStrategy &);
private:
    void InitializeLists(const GameCore::Player::Instance * player);
public:
    // XP2 declaration 0x21d8620
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>& yieldPriorities();
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>& pseudoYieldPriorities();
    VictoryStrategy();
    ~VictoryStrategy() override;
    void Initialize(GameCore::Player::Instance * player);
    void InitializePostLoad();
private:
    void StartStrategy(const GameCore::Definition::Strategy & strategy, bool signalStart);
public:
    void Uninitialize();
    void DoTurnActivate();
private:
    void EndStrategy(const GameCore::Definition::Strategy & strategy, bool signalEnd);
    // XP2 declaration 0x21d9740
    void LogVictories(bool startedExclusive) const;
public:
    void Execute(const uint32_t nThreadID) override;
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    bool IsPursuingStrategy(int iStrategyIndex) const;
private:
    friend struct StrategicLifetimeTest;
    friend class GrandStrategic;
    void applyPriorities(const Definition::Strategy& strategy, bool remove);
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

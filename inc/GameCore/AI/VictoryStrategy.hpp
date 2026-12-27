#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Definition { class Strategy; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/PseudoYieldTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI { class VictoryStrategy; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::VictoryStrategy &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::VictoryStrategy &);
}

namespace GameCore::AI {

class VictoryStrategy : public ::Platform::Job {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::VictoryStrategy &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::VictoryStrategy &);
    static const int AI_VICTORY_STRATEGIES = 499488128;
    static const int MIN_TIME_IN_STRATEGY = 20;
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_pursuingStrategies;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_forbiddenStrategies;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_mustChangeState;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_meetsExclusiveCondition;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_nextTurnChangeAllowed;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_extraStrategyConditions;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_pseudoYieldPriorities;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_yieldPriorities;
    bool m_isDone;
public:
    // XP2 declaration 0x21d87b0
    VictoryStrategy();
    // XP2 declaration 0x21d8900
    // XP2 declaration 0x21d8980
    virtual ~VictoryStrategy() = default;
    // XP2 declaration 0x21d89a0
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x21d9e40
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x21d89f0
    void InitializePostLoad();
    // XP2 declaration 0x21d8f90
    void Uninitialize();
    // XP2 declaration 0x21279a0
    void BeginTurn();
    bool IsDone() const;
    // XP2 declaration 0x21d8fd0
    void DoTurnActivate();
    // XP2 declaration 0x21d9960
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2127c80
    GameCore::FixedPoint PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const;
    // XP2 declaration 0x2127f40
    GameCore::FixedPoint YieldBonus(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x21d9ea0
    bool IsPursuingStrategy(int iStrategyIndex) const;
    // XP2 declaration 0x21d8620
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x21d8390
    void InitializeLists(const GameCore::Player::Instance * player);
    // XP2 declaration 0x21d8a70
    void StartStrategy(const GameCore::Definition::Strategy & strategy, bool signalStart);
    // XP2 declaration 0x21d9210
    void EndStrategy(const GameCore::Definition::Strategy & strategy, bool signalEnd);
    // XP2 declaration 0x21d9740
    void LogVictories(bool startedExclusive) const;
};

} // namespace GameCore::AI

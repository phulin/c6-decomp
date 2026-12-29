#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Definition { class Strategy; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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
    virtual ~VictoryStrategy();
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

namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI {

class VictorySupportFunctions {
    eastl::hash_map<unsigned int, std::function<bool (const GameCore::Player::Instance &, int, const char *)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_victoryConditionFunctions;
public:
    // XP2 declaration 0x21d9ee0
    VictorySupportFunctions();
    // XP2 declaration 0x21d9f10
    void Initialize();
    // XP2 declaration 0x21dbca0
    void Uninitialize();
    // XP2 declaration 0x21d9db0
    bool MeetsCondition(uint conditionHash, const GameCore::Player::Instance & player, int threshold, const char * stringVal);
private:
    // XP2 declaration 0x21dbcb0
    bool GoodYieldCity(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield);
    // XP2 declaration 0x21dbd90
    bool GoodYieldEmpire(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield);
    // XP2 declaration 0x21dbee0
    bool HasGreatPerson(const GameCore::Player::Instance & player, int threshold, const GameCore::Definition::GreatPersonClass * gpType);
    // XP2 declaration 0x21dbf30
    bool IsInEra(const GameCore::Player::Instance & player, int, uint eraHash);
    // XP2 declaration 0x21daab0
    bool FoundedReligion(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21daad0
    bool UnconvertedCities(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dac90
    bool HasGreatWorks(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dad10
    bool TouristsTaken(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dadd0
    bool HasTakenCapital(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dae90
    bool HasOpponents(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21daf30
    bool AheadInMilitary(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db000
    bool AheadInScore(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db0b0
    bool LeadsNextPlaceInScore(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbfb0
    bool HasDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbff0
    bool LeadsDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dc0f0
    bool PercentDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db390
    bool HasScientificWonder(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db680
    bool BehindInMilitary(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db520
    bool HasTechLead(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db5f0
    bool FinishedSpaceProject(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db770
    bool HasAgenda(const GameCore::Player::Instance & player, int threshold, const char * agendaName);
    // XP2 declaration 0x21db7f0
    bool CanSeeSettleSpot(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db850
    bool FewCities(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db870
    bool FewCityUnderThreat(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db920
    bool FewMajorWars(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db940
    bool IsInDarkAge(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db970
    bool CallLuaFunction(const GameCore::Player::Instance & player, int threshold, const char * functionName);
    // XP2 declaration 0x21dba50
    bool IsOnIsland(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dba70
    bool CannotFoundReligion(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbb50
    bool HandicapBelow(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbb70
    bool ReligionDestroyed(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbc90
    bool IsNotMajorCiv(const GameCore::Player::Instance & player, int threshold, const char *);
};

} // namespace GameCore::AI

inline void GameCore::AI::VictoryStrategy::BeginTurn() {
    this->m_isDone = false;
}
namespace GameCore::AI {
inline FixedPointT<8> VictoryStrategy::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    return m_pseudoYieldPriorities[static_cast<std::int64_t>(yield)];
}
}
namespace GameCore::AI {
inline FixedPointT<8> VictoryStrategy::YieldBonus(GameCore::YieldTypes yield) const {
    return m_yieldPriorities[static_cast<std::int64_t>(yield)];
}
}

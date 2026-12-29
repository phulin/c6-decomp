#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI {

enum class EspionageAct : int { NO_ESPIONAGE = -1, LISTENING_POST = 0, GAIN_SOURCES = 1, STEAL_TECH_BOOST = 2, STEAL_GREAT_WORK = 3, SABOTAGE_PRODUCTION = 4, STEAL_FUNDS = 5, RECRUIT_PARTISANS = 6, DISRUPT_ROCKETRY = 7, FABRICATE_SCANDAL = 8, FOMENT_UNREST = 9, NEUTRALIZE_GOVERNOR = 10, NUM_ESPIONAGE_ACTIONS = 11, };

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::AI { class EspionageAnalyzer; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI { class EspionageCityAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::EspionageCityAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::EspionageCityAnalysis &);
}

namespace GameCore::AI {

class EspionageCityAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::EspionageCityAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::EspionageCityAnalysis &);
    friend class GameCore::AI::EspionageAnalyzer;
    using iterator = GameCore::FixedPoint *;
    using const_iterator = const GameCore::FixedPoint *;
    GameCore::Player::CityID m_cityId;
    FixedPointT<8> m_actionValues[11];
    int m_numCaptures;
public:
    // XP2 declaration 0x20b00a0
    EspionageCityAnalysis() = default;
    // XP2 declaration 0x20b00e0
    void Initialize(GameCore::Player::CityID cityId, int numCaptures);
    // XP2 declaration 0x20b3da0
    const GameCore::Player::CityID & GetCity() const;
    // XP2 declaration 0x20b42a0
    GameCore::FixedPoint GetBaseScoreFor(GameCore::AI::EspionageAct action) const;
    // XP2 declaration 0x20afff0
    AutoVariableString toString() const;
    GameCore::AI::EspionageCityAnalysis::iterator begin();
    // XP2 declaration 0x20b42d0
    GameCore::AI::EspionageCityAnalysis::const_iterator begin() const;
    GameCore::AI::EspionageCityAnalysis::iterator end();
    // XP2 declaration 0x20b42e0
    GameCore::AI::EspionageCityAnalysis::const_iterator end() const;
    uint size() const;
};

} // namespace GameCore::AI

namespace GameCore::AI { class EspionageCityAnalysis; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI {

class EspionageAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::EspionageCityAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    GameCore::PlayerTypes m_playerId;
    bool m_isUpdated;
public:
    // XP2 declaration 0x20b0140
    EspionageAnalyzer();
    // XP2 declaration 0x20b0170
    void Initialize(::Types::Vector<GameCore::AI::EspionageCityAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes playerId);
    // XP2 declaration 0x20b0180
    virtual void Execute(const uint32 nThreadID);
    void ResetTurn();
    bool IsUpdated() const;
    virtual ~EspionageAnalyzer();
    EspionageAnalyzer(const EspionageAnalyzer&) = default;
    EspionageAnalyzer(EspionageAnalyzer&&) = default;
    EspionageAnalyzer& operator=(const EspionageAnalyzer&) = default;
    EspionageAnalyzer& operator=(EspionageAnalyzer&&) = default;
};

// Linux XP2 RVA 0x20b4700
 inline EspionageAnalyzer::~EspionageAnalyzer() = default;

} // namespace GameCore::AI

class FAutoArchive;
namespace GameCore::AI { class EspionageCityAnalysis; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::AI { class Espionage; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Espionage &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Espionage &);
}

namespace GameCore::AI {

class Espionage {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Espionage &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Espionage &);
public:
    static const uint AI_ESPIONAGE_LOGGING = 537919888;
private:
    FAutoArchiveClassContainer<GameCore::AI::Espionage> m_syncArchive;
    bool m_Initialized;
    GameCore::Player::Instance * m_player;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Espionage> m_priority;
    FAutoVariable<::Types::Vector<GameCore::AI::EspionageCityAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage> m_analyses;
    GameCore::AI::EspionageAnalyzer m_analyzer;
    FAutoVariable<::Types::Vector<GameCore::Player::CityID, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage> m_citySpyMemoryCityId;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage> m_citySpyMemoryCaptures;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage> m_citySpyMemoryTurn;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage> m_spyMissionsAgainstMe;
    GameCore::Message::Handle m_startTurnSignal;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_offTurnSignal;
    GameCore::Message::Handle m_onSpyDisruptRocketry;
    GameCore::Message::Handle m_onSpyGreatWorkHeist;
    GameCore::Message::Handle m_onSpyRecruitPartisans;
    GameCore::Message::Handle m_onSpySabotageProduction;
    GameCore::Message::Handle m_onSpySiphonFunds;
    GameCore::Message::Handle m_onSpyStealTechBoost;
    GameCore::Message::Handle m_onSpyFabricateScandal;
    GameCore::Message::Handle m_onSpyFomentUnrest;
    GameCore::Message::Handle m_onSpyNeutralizeGovernor;
    GameCore::Message::Handle m_onSpyBreachDam;
    FAutoVariable<bool, GameCore::AI::Espionage> m_doneOffTurn;
public:
    // XP2 declaration 0x20b1410
    Espionage();
    // XP2 declaration 0x20b1b30
    ~Espionage();
    // XP2 declaration 0x20b1c40
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x20b1d00
    void Uninitialize();
    // XP2 declaration 0x20b1dc0
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x20b1dd0
    GameCore::AI::EspionageAct GetBestOpFor(GameCore::Player::CityID city, const GameCore::Unit::Instance * spy) const;
    // XP2 declaration 0x20b2040
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x20b2a90
    void NoteCapturedSpy(const GameCore::Player::CityID & cityId, GameCore::PlayerTypes player);
    // XP2 declaration 0x20b2bd0
    GameCore::UnitOperationTypes GetMostUsedSpyMission() const;
    // XP2 declaration 0x20b1ad0
    static GameCore::UnitOperationTypes GetUnitOperationType(GameCore::AI::EspionageAct act);
    // XP2 declaration 0x20b13b0
    static GameCore::UnitOperationTypes GetUnitOperationOperationType(GameCore::AI::EspionageAct act);
    // XP2 declaration 0x20b9ef0
    FAutoArchive & GetAutoArchive();
private:
    // XP2 declaration 0x20aff30
    void InitArchive();
    // XP2 declaration 0x20af990
    void InitializeSignals();
    // XP2 declaration 0x20b2c70
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x20b2ef0
    void OnSpyMissionCompleted(GameCore::AI::EspionageAct spyMission, GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected);
};

inline GameCore::FixedPoint EspionageCityAnalysis::GetBaseScoreFor(GameCore::AI::EspionageAct action) const {
    return m_actionValues[static_cast<int>(action)];
}
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20b3da0
inline const GameCore::Player::CityID & EspionageCityAnalysis::GetCity() const {
    return m_cityId;
}

// Linux XP2 RVA 0x20b42d0
inline GameCore::AI::EspionageCityAnalysis::const_iterator EspionageCityAnalysis::begin() const {
    return m_actionValues;
}

// Linux XP2 RVA 0x20b42e0
inline GameCore::AI::EspionageCityAnalysis::const_iterator EspionageCityAnalysis::end() const {
    return m_actionValues + 11;
}

inline FAutoArchive & Espionage::GetAutoArchive() {
    return m_syncArchive;
}
}

#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore::AI { class EspionageCityAnalysis; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/EspionageAct.hpp"
#include "GameCore/AI/EspionageAnalyzer.hpp"
#include "GameCore/AI/OffTurnProcessingStatus.hpp"
#include "GameCore/AI/ShouldContinueFunction.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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
    ~Espionage() = default;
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

} // namespace GameCore::AI

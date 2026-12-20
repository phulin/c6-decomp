#pragma once

#include "Serialization/GlobalAiStream.hpp"

#include "FAutoArchive.hpp"
#include "GameCore/AI/EspionageAnalyzer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/Player/CityID.hpp"
#include <array>
#include <memory>

namespace GameCore::AI {

enum class EspionageAct : int {
    NO_ESPIONAGE = -1, LISTENING_POST, GAIN_SOURCES, STEAL_TECH_BOOST, STEAL_GREAT_WORK,
    SABOTAGE_PRODUCTION, STEAL_FUNDS, RECRUIT_PARTISANS, DISRUPT_ROCKETRY,
    FABRICATE_SCANDAL, FOMENT_UNREST, NEUTRALIZE_GOVERNOR, NUM_ESPIONAGE_ACTIONS
};

class Espionage {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Espionage&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Espionage&);
    void writeFields(Serialization::OStream&) const;
    void readFields(Serialization::IStream&);
    static void loadArchiveFields(void*, Serialization::IStream&);

    template<class T> using Vector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;
    // A host may release its operation world before the native message handles.
    std::array<std::shared_ptr<Message::ISignal>, 9> missionEndpoints{};
    std::shared_ptr<Message::ISignal> activationEndpoint{};
    void InitializeSignals();
    void InitArchive();
public:
    static GameCore::UnitOperationTypes GetUnitOperationOperationType(GameCore::AI::EspionageAct act);
    Espionage();
    static GameCore::UnitOperationTypes GetUnitOperationType(GameCore::AI::EspionageAct act);
    ~Espionage();
    bool Initialize(GameCore::Player::Instance * player);
    void Uninitialize();
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x20b1dd0
    GameCore::AI::EspionageAct GetBestOpFor(GameCore::Player::CityID city, const GameCore::Unit::Instance * spy) const;
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x20b2a90
    void NoteCapturedSpy(const GameCore::Player::CityID & cityId, GameCore::PlayerTypes player);
    GameCore::UnitOperationTypes GetMostUsedSpyMission() const;
private:
    // XP2 declaration 0x20b2c70
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    void OnSpyMissionCompleted(GameCore::AI::EspionageAct spyMission, GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected);
public:
    // DWARF: FAutoArchive & GetAutoArchive();
    ::FAutoArchive & GetAutoArchive();
private:
    static const unsigned int AI_ESPIONAGE_LOGGING = 537919888U;
    ::FAutoArchiveClassContainer<GameCore::AI::Espionage> m_syncArchive{*this, "AI::Espionage"};  // 0x0
    bool m_Initialized = false;  // 0x98
    GameCore::Player::Instance* m_player = nullptr;  // 0xa0
    ::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Espionage> m_priority{"m_priority", m_syncArchive, Control::ControlPriority{2}};  // 0xa8
    FAutoVariable<Vector<GameCore::AI::EspionageCityAnalysis>, GameCore::AI::Espionage> m_analyses{"m_analyses", m_syncArchive};  // 0xc0
    GameCore::AI::EspionageAnalyzer m_analyzer;  // 0xe8
    FAutoVariable<Vector<GameCore::Player::CityID>, GameCore::AI::Espionage> m_citySpyMemoryCityId{"m_citySpyMemoryCityId", m_syncArchive};  // 0x120
    FAutoVariable<Vector<int>, GameCore::AI::Espionage> m_citySpyMemoryCaptures{"m_citySpyMemoryCaptures", m_syncArchive};  // 0x148
    FAutoVariable<Vector<int>, GameCore::AI::Espionage> m_citySpyMemoryTurn{"m_citySpyMemoryTurn", m_syncArchive};  // 0x170
    FAutoVariable<Vector<int>, GameCore::AI::Espionage> m_spyMissionsAgainstMe{"m_spyMissionsAgainstMe", m_syncArchive};  // 0x198
    GameCore::Message::Handle m_startTurnSignal;  // 0x1c0
    GameCore::Message::Handle m_turnActivatedSignal;  // 0x1d0
    GameCore::Message::Handle m_offTurnSignal;  // 0x1e0
    GameCore::Message::Handle m_onSpyDisruptRocketry;  // 0x1f0
    GameCore::Message::Handle m_onSpyGreatWorkHeist;  // 0x200
    GameCore::Message::Handle m_onSpyRecruitPartisans;  // 0x210
    GameCore::Message::Handle m_onSpySabotageProduction;  // 0x220
    GameCore::Message::Handle m_onSpySiphonFunds;  // 0x230
    GameCore::Message::Handle m_onSpyStealTechBoost;  // 0x240
    GameCore::Message::Handle m_onSpyFabricateScandal;  // 0x250
    GameCore::Message::Handle m_onSpyFomentUnrest;  // 0x260
    GameCore::Message::Handle m_onSpyNeutralizeGovernor;  // 0x270
    GameCore::Message::Handle m_onSpyBreachDam;  // 0x280
    ::FAutoVariable<bool, GameCore::AI::Espionage> m_doneOffTurn{"m_doneOffTurn", m_syncArchive, false};  // 0x290
};

} // namespace GameCore::AI

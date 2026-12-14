#pragma once

#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class Espionage {
    // XP2 declaration 0x20af990
    void InitializeSignals();
    // XP2 declaration 0x20aff30
    void InitArchive();
public:
    // XP2 declaration 0x20b13b0
    static GameCore::UnitOperationTypes GetUnitOperationOperationType(GameCore::AI::EspionageAct act);
    // XP2 declaration 0x20b1410
    Espionage();
    // XP2 declaration 0x20b1ad0
    static GameCore::UnitOperationTypes GetUnitOperationType(GameCore::AI::EspionageAct act);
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
private:
    // XP2 declaration 0x20b2c70
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x20b2ef0
    void OnSpyMissionCompleted(GameCore::AI::EspionageAct spyMission, GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected);
public:
    // XP2 declaration 0x20b9ef0
    // DWARF: FAutoArchive & GetAutoArchive();
    ::c6::FAutoArchive & GetAutoArchive();
private:
    xp2::Type<"const uint"> AI_ESPIONAGE_LOGGING;
    ::c6::FAutoArchiveClassContainer<GameCore::AI::Espionage> m_syncArchive{*this, "AI::Espionage"};  // 0x0
    bool m_Initialized;  // 0x98
    GameCore::Player::Instance * m_player;  // 0xa0
    ::c6::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Espionage> m_priority;  // 0xa8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage>"> m_analyses;  // 0xc0
    xp2::Type<"GameCore::AI::EspionageAnalyzer"> m_analyzer;  // 0xe8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage>"> m_citySpyMemoryCityId;  // 0x120
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage>"> m_citySpyMemoryCaptures;  // 0x148
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage>"> m_citySpyMemoryTurn;  // 0x170
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage>"> m_spyMissionsAgainstMe;  // 0x198
    xp2::Type<"GameCore::Message::Handle"> m_startTurnSignal;  // 0x1c0
    xp2::Type<"GameCore::Message::Handle"> m_turnActivatedSignal;  // 0x1d0
    xp2::Type<"GameCore::Message::Handle"> m_offTurnSignal;  // 0x1e0
    xp2::Type<"GameCore::Message::Handle"> m_onSpyDisruptRocketry;  // 0x1f0
    xp2::Type<"GameCore::Message::Handle"> m_onSpyGreatWorkHeist;  // 0x200
    xp2::Type<"GameCore::Message::Handle"> m_onSpyRecruitPartisans;  // 0x210
    xp2::Type<"GameCore::Message::Handle"> m_onSpySabotageProduction;  // 0x220
    xp2::Type<"GameCore::Message::Handle"> m_onSpySiphonFunds;  // 0x230
    xp2::Type<"GameCore::Message::Handle"> m_onSpyStealTechBoost;  // 0x240
    xp2::Type<"GameCore::Message::Handle"> m_onSpyFabricateScandal;  // 0x250
    xp2::Type<"GameCore::Message::Handle"> m_onSpyFomentUnrest;  // 0x260
    xp2::Type<"GameCore::Message::Handle"> m_onSpyNeutralizeGovernor;  // 0x270
    xp2::Type<"GameCore::Message::Handle"> m_onSpyBreachDam;  // 0x280
    ::c6::FAutoVariable<bool, GameCore::AI::Espionage> m_doneOffTurn;  // 0x290
};

} // namespace GameCore::AI

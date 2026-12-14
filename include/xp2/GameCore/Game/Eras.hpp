#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class Eras : public GameCore::Game::Component::IInstance {
public:
    class PlayerChoices;
    class PlayerScores;
    class PlayerThresholds;
    // XP2 declaration 0x2994970
    static GameCore::Game::Eras * CreateComponent();
private:
    // XP2 declaration 0x2996140
    void InitializeLogging();
public:
    // XP2 declaration 0x29962c0
    virtual void Uninitialize();
private:
    // XP2 declaration 0x2997910
    void LogTopGlobalMoments(GameCore::EraTypes eEra, const GameCore::Game::History::MomentList & vMoments);
    // XP2 declaration 0x2998b70
    // DWARF: void SendQuestRecordedNotification(GameCore::PlayerTypes ePlayer, Localization::String szEra, GameCore::Game::Eras::EraScoreTypes eScore);
    void SendQuestRecordedNotification(GameCore::PlayerTypes ePlayer, xp2::Type<"Localization::String"> szEra, xp2::Type<"GameCore::Game::Eras::EraScoreTypes"> eScore);
    // XP2 declaration 0x299a620
    // DWARF: void LogGoldenAgesAndDarkAges(GameCore::EraTypes eEra, const eastl::vector<bool, eastl::allocator> & vPreviousGoldenAges, const eastl::vector<bool, eastl::allocator> & vPreviousDarkAges);
    void LogGoldenAgesAndDarkAges(GameCore::EraTypes eEra, const xp2::Type<"eastl::vector<bool, eastl::allocator>"> & vPreviousGoldenAges, const xp2::Type<"eastl::vector<bool, eastl::allocator>"> & vPreviousDarkAges);
    // XP2 declaration 0x299ab90
    void LogPrideMoment(int momentId, GameCore::MomentTypes momentType, GameCore::PlayerTypes player);
public:
    // XP2 declaration 0x299e4d0
    // XP2 declaration 0x299e700
    virtual ~Eras();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const int"> GAME_ERAS_LOGGING;
    xp2::Type<"const uint"> GAME_ERA_MOMENTS_LOG_ID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::Eras>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<GameCore::EraTypes, GameCore::Game::Eras>"> m_eCurrentGameEra;  // 0xb0
    xp2::Type<"FAutoVariable<int, GameCore::Game::Eras>"> m_iCurrentEraStartTurn;  // 0xc8
    xp2::Type<"FAutoVariable<int, GameCore::Game::Eras>"> m_iNextEraCountdown;  // 0xe0
    xp2::Type<"FAutoVariable<bool, GameCore::Game::Eras>"> m_bPlayerErasChanged;  // 0xf8
    xp2::Type<"FAutoVariable<bool, GameCore::Game::Eras>"> m_bStartingThresholdsCalculated;  // 0x110
    xp2::Type<"FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::Eras>"> m_vCurrentGoldenAges;  // 0x128
    xp2::Type<"FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::Eras>"> m_vCurrentDarkAges;  // 0x158
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras>"> m_vSuperGoldenAgeCredits;  // 0x188
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras>"> m_vAlwaysAllowCommemorationQuestCounts;  // 0x1b8
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras>"> m_vExtraEraScorePerPrideMoment;  // 0x1e8
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras>"> m_vMinScoreForExtraEraScore;  // 0x218
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>, GameCore::Game::Eras>"> m_vCurrentScores;  // 0x248
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>, GameCore::Game::Eras>"> m_vPreviousScores;  // 0x278
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>, GameCore::Game::Eras>"> m_vPreviousPreviousScores;  // 0x2a8
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerChoices, eastl::allocator>, GameCore::Game::Eras>"> m_vCurrentChoices;  // 0x2d8
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerThresholds, eastl::allocator>, GameCore::Game::Eras>"> m_vCurrentThresholds;  // 0x308
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerThresholds, eastl::allocator>, GameCore::Game::Eras>"> m_vPreviousThresholds;  // 0x338
    xp2::Type<"GameCore::Message::Handle"> m_kOnTechnologyBoostTriggeredHandle;  // 0x368
    xp2::Type<"GameCore::Message::Handle"> m_kOnCivicBoostTriggeredHandle;  // 0x378
    xp2::Type<"GameCore::Message::Handle"> m_kOnTechnologyResearchedHandle;  // 0x388
    xp2::Type<"GameCore::Message::Handle"> m_kOnCivicCulturevatedHandle;  // 0x398
    xp2::Type<"GameCore::Message::Handle"> m_kOnCityChangesReligionHandle;  // 0x3a8
    xp2::Type<"GameCore::Message::Handle"> m_kOnDistrictConstructedHandle;  // 0x3b8
    xp2::Type<"GameCore::Message::Handle"> m_kOnCombatOccurredHandle;  // 0x3c8
    xp2::Type<"GameCore::Message::Handle"> m_kOnTradeRouteEndedHandle;  // 0x3d8
    xp2::Type<"GameCore::Message::Handle"> m_kOnFindNewContinentHandle;  // 0x3e8
    xp2::Type<"GameCore::Message::Handle"> m_kOnFindWonderHandle;  // 0x3f8
    xp2::Type<"GameCore::Message::Handle"> m_kOnAchieveMomentHandle;  // 0x408
    xp2::Type<"GameCore::Message::Handle"> m_kOnBuildingConstructedHandle;  // 0x418
    xp2::Type<"GameCore::Message::Handle"> m_kOnSpyDisruptRocketry;  // 0x428
    xp2::Type<"GameCore::Message::Handle"> m_kOnSpyGreatWorkHeist;  // 0x438
    xp2::Type<"GameCore::Message::Handle"> m_kOnSpyRecruitPartisans;  // 0x448
    xp2::Type<"GameCore::Message::Handle"> m_kOnSpySabotageProduction;  // 0x458
    xp2::Type<"GameCore::Message::Handle"> m_kOnSpySiphonFunds;  // 0x468
    xp2::Type<"GameCore::Message::Handle"> m_kOnSpyStealTechBoost;  // 0x478
    xp2::Type<"GameCore::Message::Handle"> m_kOnSpyFabricateScandal;  // 0x488
    xp2::Type<"GameCore::Message::Handle"> m_kOnSpyFomentUnrest;  // 0x498
    xp2::Type<"GameCore::Message::Handle"> m_kOnSpyNeutralizeGovernor;  // 0x4a8
    xp2::Type<"GameCore::Message::Handle"> m_kOnSpyBreachDam;  // 0x4b8
    xp2::Type<"GameCore::Message::Handle"> m_kOnArtifactExtracted;  // 0x4c8
    xp2::Type<"GameCore::Message::Handle"> m_kOnGreatPersonCreated;  // 0x4d8
    xp2::Type<"GameCore::Message::Handle"> m_kOnTeamVictorious;  // 0x4e8
    xp2::Type<"GameCore::Message::Handle"> m_kOnPromotionEarned;  // 0x4f8
};

class Eras::PlayerChoices {
public:
    // XP2 declaration 0x29945c0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x299def0
    Eras::PlayerChoices & operator=(const Eras::PlayerChoices &);
    // XP2 declaration 0x299df30
    ~PlayerChoices();
    // XP2 declaration 0x299f730
    Eras::PlayerChoices & operator=(Eras::PlayerChoices &&);
private:
    xp2::Type<"GameCore::Game::Eras::CommemorateOptions"> vCommemorateOptions;  // 0x0
    xp2::Type<"GameCore::Game::Eras::ComplimentOptions"> vComplimentOptions;  // 0x20
    xp2::Type<"GameCore::Game::Eras::ActiveCommemorations"> vActiveCommemorations;  // 0x40
    int iNumAllowedCommemorations;  // 0x60
};

class Eras::PlayerScores {
public:
    // XP2 declaration 0x2994290
    String::Basic GetLogString() const;
    // XP2 declaration 0x29943c0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x299e170
    ~PlayerScores();
private:
    xp2::Type<"GameCore::Game::Eras::EraScores"> vEraScores;  // 0x0
    int iEraScorePerTechBoost;  // 0x20
    int iEraScorePerCivicBoost;  // 0x24
    int iEraScorePerCurrentTech;  // 0x28
    int iEraScorePerCurrentCivic;  // 0x2c
    int iEraScorePerCityReligionConversion;  // 0x30
    int iEraScorePerDistrictConstructed;  // 0x34
    int iEraScorePerNonBarbarianUnitKilled;  // 0x38
    int iEraScorePerCorpsKilled;  // 0x3c
    int iEraScorePerArmyKilled;  // 0x40
    int iEraScorePerTradeRouteCompleted;  // 0x44
    int iEraScorePerContinentDiscovered;  // 0x48
    int iEraScorePerNaturalWonderDiscovered;  // 0x4c
    int iEraScorePerNonBarbarianUnitSeaKilled;  // 0x50
    int iEraScorePerScienceBuildingConstructed;  // 0x54
    int iEraScorePerCultureBuildingConstructed;  // 0x58
    int iEraScorePerAerodromeBuildingConstructed;  // 0x5c
    int iEraScorePerIndustrialBuildingConstructed;  // 0x60
    int iEraScorePerSpySuccessfulMission;  // 0x64
    int iEraScorePerArtifactExtracted;  // 0x68
    int iEraScorePerGreatPersonEarned;  // 0x6c
    int iEraScorePerNonBarbarianUnitKilledByGDR;  // 0x70
    int iEraScorePerUnitPromotionEarned;  // 0x74
};

class Eras::PlayerThresholds {
public:
    // XP2 declaration 0x2994840
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x299e250
    ~PlayerThresholds();
    // XP2 declaration 0x29a0430
    Eras::PlayerThresholds & operator=(const Eras::PlayerThresholds &);
    // XP2 declaration 0x29a0550
    PlayerThresholds(const Eras::PlayerThresholds &);
    // XP2 declaration 0x29a0850
    PlayerThresholds(Eras::PlayerThresholds &&);
    // XP2 declaration 0x29a09a0
    Eras::PlayerThresholds & operator=(Eras::PlayerThresholds &&);
private:
    int iGoldenAgeBaseThreshold;  // 0x0
    int iDarkAgeBaseThreshold;  // 0x4
    int iBaseline;  // 0x8
    xp2::Type<"GameCore::Game::Eras::ThresholdShifts"> vThresholdShifts;  // 0x10
};

} // namespace xp2::GameCore::Game

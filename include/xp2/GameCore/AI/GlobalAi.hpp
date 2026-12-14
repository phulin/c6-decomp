#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class GlobalAi {
public:
    // XP2 declaration 0x1fcc340
    // DWARF: GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport> & GetTechBoostHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>"> & GetTechBoostHandler();
    // XP2 declaration 0x1fcc610
    GameCore::AI::BoostSupportFunctions & GetBoostSupport();
    // XP2 declaration 0x1fcc8e0
    int GetHorizon(GameCore::AI::ValueHorizon horizon) const;
    // XP2 declaration 0x1fe2740
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetProjectModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetProjectModifierAnalyzers() const;
    // XP2 declaration 0x1fe4270
    // DWARF: GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> > & GetCityEventHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >"> & GetCityEventHandler();
    // XP2 declaration 0x1fe5720
    unsigned int GetNumStartingCities() const;
    // XP2 declaration 0x201cd20
    GameCore::AI::Control::Factory & GetControlFactory();
    // XP2 declaration 0x2020cb0
    void ProcessAi();
    // XP2 declaration 0x2020e80
    void EndAiProcessing();
    // XP2 declaration 0x2037ae0
    const GameCore::AI::CongressSupport & GetCongressSupport() const;
    // XP2 declaration 0x203a900
    // DWARF: GameCore::AI::Lists::Handler<bool> & GetCivicsHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<bool>"> & GetCivicsHandler();
    // XP2 declaration 0x203a910
    // DWARF: GameCore::AI::Lists::Handler<bool> & GetPoliciesHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<bool>"> & GetPoliciesHandler();
    // XP2 declaration 0x203a920
    // DWARF: GameCore::AI::Lists::Handler<int> & GetResolutionHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetResolutionHandler();
    // XP2 declaration 0x203a930
    // DWARF: GameCore::AI::Lists::Handler<int> & GetDiscussionHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetDiscussionHandler();
    // XP2 declaration 0x203af60
    GameCore::AI::GameEffectAnalyzer & GetEffectAnalyzer();
    // XP2 declaration 0x206e310
    // DWARF: GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference> & GetAllianceHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>"> & GetAllianceHandler();
    // XP2 declaration 0x206e320
    // DWARF: GameCore::AI::Lists::Handler<int> & GetDiploActionHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetDiploActionHandler();
    // XP2 declaration 0x208e540
    GameCore::AI::DiplomaticActionEvaluators & GetDiplomaticActionEvaluators();
    // XP2 declaration 0x208ebb0
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetAllianceModifierAnalyzers(int allianceLevel) const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetAllianceModifierAnalyzers(int allianceLevel) const;
    // XP2 declaration 0x2096830
    const GameCore::AI::DiplomaticSupport & GetDiplomaticSupport() const;
    // XP2 declaration 0x20a8a90
    // DWARF: GameCore::AI::Lists::Handler<int> & GetSavingsHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetSavingsHandler();
    // XP2 declaration 0x20b9ee0
    GameCore::AI::EspionageManager & GetEspionageManager();
private:
    // XP2 declaration 0x20f41d0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x20f42d0
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x20f59a0
    GlobalAi();
    // XP2 declaration 0x20f6760
    ~GlobalAi();
    // XP2 declaration 0x20f6b10
    void Initialize();
private:
    // XP2 declaration 0x20f8560
    void OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason);
    // XP2 declaration 0x20f99d0
    void InitArchive();
public:
    // XP2 declaration 0x20f9a10
    void InitializeAiSystems();
    // XP2 declaration 0x20f9a30
    void InitializeAnalyzers();
private:
    // XP2 declaration 0x20f9a40
    void InitializeModifierAnalyzers();
public:
    // XP2 declaration 0x20fa820
    void Uninitialize();
    // XP2 declaration 0x20faa30
    void WaitForJobs();
    // XP2 declaration 0x20faa70
    void InitializeFromStartPositions();
    // XP2 declaration 0x20fafb0
    void InitializePostLoad();
    // XP2 declaration 0x20fafc0
    GameCore::FixedPoint GetAverageYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x20faff0
    GameCore::FixedPoint GetAverageYieldError(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x20fb020
    void SubmitJob(Platform::Job & job, const char * jobName);
    // XP2 declaration 0x20fb070
    void RunJobs();
    // XP2 declaration 0x20fb0c0
    bool AreJobsRunning() const;
    // XP2 declaration 0x20fb0d0
    static bool HasAiPersonality(const GameCore::Player::Instance * player);
    // XP2 declaration 0x20fb0f0
    static GameCore::LeaderTypes GetLeaderType(const GameCore::Player::Instance * player);
    // XP2 declaration 0x20fb190
    static GameCore::AgendaTypes GetHistoricalAgenda(const GameCore::Player::Instance * player);
    // XP2 declaration 0x20fb200
    static const GameCore::AI::GlobalAi & Get();
    // XP2 declaration 0x20fb210
    static const GameCore::AI::GlobalAi & Get(const GameCore::Game::IInstance * pkGame);
    // XP2 declaration 0x20fb220
    static GameCore::AI::GlobalAi & Edit();
    // XP2 declaration 0x20fb230
    static GameCore::AI::GlobalAi & Edit(GameCore::Game::IInstance * pkGame);
    // XP2 declaration 0x20fb240
    static bool IsInstanced();
    // XP2 declaration 0x20fb260
    static bool IsInstanced(const GameCore::Game::IInstance * pkGame);
    // XP2 declaration 0x2118e40
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetGovernorModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetGovernorModifierAnalyzers() const;
    // XP2 declaration 0x2118f90
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetGovernorPromotionModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetGovernorPromotionModifierAnalyzers() const;
    // XP2 declaration 0x2126540
    // DWARF: GameCore::AI::Lists::Handler<int> & GetWondersHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetWondersHandler();
    // XP2 declaration 0x2126550
    // DWARF: GameCore::AI::Lists::Handler<int> & GetDistrictsHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetDistrictsHandler();
    // XP2 declaration 0x2126560
    // DWARF: GameCore::AI::Lists::Handler<int> & GetCitySpecializationHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetCitySpecializationHandler();
    // XP2 declaration 0x2126570
    // DWARF: GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation> & GetCitySiteHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>"> & GetCitySiteHandler();
    // XP2 declaration 0x21272d0
    // DWARF: GameCore::AI::Lists::Handler<int> & GetAgendaHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetAgendaHandler();
    // XP2 declaration 0x21272e0
    // DWARF: GameCore::AI::Lists::Handler<int> & GetCommemorationsHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetCommemorationsHandler();
    // XP2 declaration 0x21272f0
    // DWARF: GameCore::AI::Lists::Handler<int> & GetCitySettlementHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetCitySettlementHandler();
    // XP2 declaration 0x2127300
    // DWARF: GameCore::AI::Lists::Handler<int> & GetUnitPriorityHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetUnitPriorityHandler();
    // XP2 declaration 0x2127310
    // DWARF: GameCore::AI::Lists::Handler<FixedPointT<8> > & GetYieldBonusHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >"> & GetYieldBonusHandler();
    // XP2 declaration 0x2127320
    // DWARF: GameCore::AI::Lists::Handler<FixedPointT<8> > & GetYieldSensitivityHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >"> & GetYieldSensitivityHandler();
    // XP2 declaration 0x2127330
    // DWARF: GameCore::AI::Lists::Handler<FixedPointT<8> > & GetPseudoYieldBonusHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >"> & GetPseudoYieldBonusHandler();
    // XP2 declaration 0x2127340
    // DWARF: GameCore::AI::Lists::Handler<int> & GetProjectsHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetProjectsHandler();
    // XP2 declaration 0x2127d20
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCommemorationModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetCommemorationModifierAnalyzers() const;
    // XP2 declaration 0x2127fd0
    GameCore::FixedPoint GetDefaultAiDiscount() const;
    // XP2 declaration 0x214f620
    // DWARF: GameCore::AI::Lists::Handler<int> & GetOperationsHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetOperationsHandler();
    // XP2 declaration 0x214f630
    // DWARF: GameCore::AI::Lists::Handler<int> & GetPerWarOperationsHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetPerWarOperationsHandler();
    // XP2 declaration 0x214f640
    // DWARF: GameCore::AI::Lists::Handler<FixedPointT<8> > & GetUnitPreferenceHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >"> & GetUnitPreferenceHandler();
    // XP2 declaration 0x214f650
    // DWARF: GameCore::AI::Lists::Handler<FixedPointT<8> > & GetScoutUseHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >"> & GetScoutUseHandler();
    // XP2 declaration 0x215a9f0
    // DWARF: GameCore::AI::Lists::Handler<int> & GetTacticsMoveHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetTacticsMoveHandler();
    // XP2 declaration 0x215aa00
    // DWARF: GameCore::AI::Lists::Handler<int> & GetHomelandMoveHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetHomelandMoveHandler();
    // XP2 declaration 0x21664a0
    GameCore::AI::Operation::OperationConditionFunctions & GetOperationsSupport();
    // XP2 declaration 0x2183450
    GameCore::AI::ReligiousManager & GetReligiousManager();
    // XP2 declaration 0x218a100
    // DWARF: GameCore::AI::Lists::Handler<bool> & GetTechsHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<bool>"> & GetTechsHandler();
    // XP2 declaration 0x21c1230
    const GameCore::AI::UnitEfficiencyManager & GetUnitEfficiencyManager() const;
    // XP2 declaration 0x21c14b0
    bool IsInitialized() const;
    // XP2 declaration 0x21d5230
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetBuildingModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetBuildingModifierAnalyzers() const;
    // XP2 declaration 0x21d5700
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetDistrictModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetDistrictModifierAnalyzers() const;
    // XP2 declaration 0x21d5d60
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetImprovementModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetImprovementModifierAnalyzers() const;
    // XP2 declaration 0x21d6210
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCongressResolutionOptionOneModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetCongressResolutionOptionOneModifierAnalyzers() const;
    // XP2 declaration 0x21d6220
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCongressResolutionOptionTwoModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetCongressResolutionOptionTwoModifierAnalyzers() const;
    // XP2 declaration 0x21d6310
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetPolicyModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetPolicyModifierAnalyzers() const;
    // XP2 declaration 0x21d63b0
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetUnitAbilityModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetUnitAbilityModifierAnalyzers() const;
    // XP2 declaration 0x21dd450
    GameCore::AI::VictorySupportFunctions & GetVictorySupport();
    // XP2 declaration 0x21dd530
    // DWARF: GameCore::AI::Lists::Handler<int> & GetVictoryStrategyHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> & GetVictoryStrategyHandler();
    // XP2 declaration 0x21ddad0
    // DWARF: GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo> & GetTriggeredTreesHandler();
    xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>"> & GetTriggeredTreesHandler();
    // XP2 declaration 0x28e1440
    GameCore::AI::MayhemTracker & GetMayhemTracker();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::AI::GlobalAi>"> m_syncArchive;  // 0x0
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GlobalAi>"> m_yieldAdvantage;  // 0x98
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GlobalAi>"> m_yieldError;  // 0xc0
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::GlobalAi>"> m_numStartingCities;  // 0xe8
    xp2::Type<"FAutoVariable<int, GameCore::AI::GlobalAi>"> m_processingAis;  // 0x100
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::GlobalAi>"> m_defaultAiDiscount;  // 0x118
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GlobalAi>"> m_valueHorizons;  // 0x130
    xp2::Type<"FAutoVariable<GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi>"> m_mayhemTracker;  // 0x158
    xp2::Type<"FAutoVariable<GameCore::AI::Control::Factory, GameCore::AI::GlobalAi>"> m_controlFactory;  // 0x170
    xp2::Type<"GameCore::AI::UnitEfficiencyManager"> m_unitEfficiencies;  // 0x188
    xp2::Type<"GameCore::AI::GameEffectAnalyzer"> m_gameEffectsAnalyzer;  // 0x1d0
    xp2::Type<"GameCore::AI::BoostSupportFunctions"> m_boostSupport;  // 0x2f0
    xp2::Type<"GameCore::AI::DiplomaticSupport"> m_diplomaticSupport;  // 0x318
    xp2::Type<"GameCore::AI::CongressSupport"> m_congressSupport;  // 0x368
    xp2::Type<"GameCore::AI::Operation::OperationConditionFunctions"> m_operationsSupport;  // 0x390
    xp2::Type<"GameCore::AI::VictorySupportFunctions"> m_victorySupport;  // 0x3b8
    xp2::Type<"std::__1::unique_ptr<GameCore::AI::DiplomaticActionEvaluators, std::__1::default_delete<GameCore::AI::DiplomaticActionEvaluators> >"> m_diplomaticActionEvaluators;  // 0x3e0
    xp2::Type<"GameCore::AI::EspionageManager"> m_espionageManager;  // 0x3e8
    xp2::Type<"GameCore::AI::ReligiousManager"> m_religiousManager;  // 0x408
    Platform::JobSet m_aiJobs;  // 0x428
    Platform::JobListHandle m_aiJobList;  // 0x438
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_favoredAgendaQuery;  // 0x440
    xp2::Type<"GameCore::AI::Lists::Handler<bool>"> m_favoredCivicQuery;  // 0x590
    xp2::Type<"GameCore::AI::Lists::Handler<bool>"> m_favoredPolicyQuery;  // 0x6e0
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_favoredProjectQuery;  // 0x830
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_favoredResolutionQuery;  // 0x980
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_favoredDiscussionQuery;  // 0xad0
    xp2::Type<"GameCore::AI::Lists::Handler<bool>"> m_favoredTechQuery;  // 0xc20
    xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>"> m_triggeredBehaviorTreesQuery;  // 0xd70
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_favoredWonderQuery;  // 0xed0
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_favoredDistrictQuery;  // 0x1020
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_favoredCommemorationsQuery;  // 0x1170
    xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>"> m_techBoostSupportQuery;  // 0x12c0
    xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>"> m_favoredAllianceQuery;  // 0x1450
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_favoredDiploActionQuery;  // 0x15a0
    xp2::Type<"GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>"> m_citySiteQuery;  // 0x16f0
    xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >"> m_playerPseudoYieldBonusQuery;  // 0x18b0
    xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >"> m_scoutUseQuery;  // 0x1a00
    xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >"> m_playerYieldBonusQuery;  // 0x1b50
    xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >"> m_playerYieldSensitivityQuery;  // 0x1ca0
    xp2::Type<"GameCore::AI::Lists::Handler<FixedPointT<8> >"> m_unitPreferenceQuery;  // 0x1df0
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_citySettlementQuery;  // 0x1f40
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_citySpecializationQuery;  // 0x2090
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_homelandMoveQuery;  // 0x21e0
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_savingsQuery;  // 0x2330
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_tacticalMoveQuery;  // 0x2480
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_operationsQuery;  // 0x25d0
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_perWarOperationsQuery;  // 0x2720
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_unitPriorityQuery;  // 0x2870
    xp2::Type<"GameCore::AI::Lists::Handler<int>"> m_victoryStrategyQuery;  // 0x29c0
    xp2::Type<"GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_cityTriggersQuery;  // 0x2b10
    xp2::Type<"const int"> NUM_ALLIANCE_LEVELS;
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >[4]"> m_allianceModifiers;  // 0x2c60
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_buildingModifiers;  // 0x2cc0
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_commemorationModifiers;  // 0x2cd8
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_congressResolutionOptOneModifiers;  // 0x2cf0
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_congressResolutionOptTwoModifiers;  // 0x2d08
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_districtModifiers;  // 0x2d20
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_governorModifiers;  // 0x2d38
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_governorPromotionModifiers;  // 0x2d50
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_improvementModifiers;  // 0x2d68
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_playerModifiers;  // 0x2d80
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_policyModifiers;  // 0x2d98
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_projectModifiers;  // 0x2db0
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_unitAbilityModifiers;  // 0x2dc8
    xp2::Type<"GameCore::Message::Handle"> m_combatHandle;  // 0x2de0
    xp2::Type<"GameCore::Message::Handle"> m_denounceHandle;  // 0x2df0
    xp2::Type<"GameCore::Message::Handle"> m_nuclearLaunchHandle;  // 0x2e00
    xp2::Type<"GameCore::Message::Handle"> m_buildingPillageHandle;  // 0x2e10
    xp2::Type<"GameCore::Message::Handle"> m_districtPillageHandle;  // 0x2e20
    xp2::Type<"GameCore::Message::Handle"> m_pillageHandle;  // 0x2e30
    xp2::Type<"GameCore::Message::Handle"> m_playerLostHandle;  // 0x2e40
    xp2::Type<"GameCore::Message::Handle"> m_warHandle;  // 0x2e50
    xp2::Type<"GameCore::Message::Handle"> m_playerIntroducedHandle;  // 0x2e60
    GameCore::AI::InitializationState m_eState;  // 0x2e70
    bool m_bJobsRunning;  // 0x2e74
    bool m_bJobsReleasedGameCoreLock;  // 0x2e75
    int s_barbarianLeader;
};

} // namespace xp2::GameCore::AI

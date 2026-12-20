#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Message/Handle.hpp"
#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "Types/Vector.hpp"
#include "Platform/JobSet.hpp"
#include "Simulation/AiIndices.hpp"
#include "GameCore/AI/BoostSupportFunctions.hpp"
#include "GameCore/AI/MayhemTracker.hpp"
#include "GameCore/AI/VictorySupportFunctions.hpp"
#include "GameCore/AI/DiplomaticSupport.hpp"
#include "GameCore/AI/CongressSupport.hpp"
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/Lists/Handler.hpp"
#include "GameCore/AI/TriggeredTreeInfo.hpp"
#include "GameCore/AI/UnitEfficiencyManager.hpp"
#include "GameCore/AI/EspionageManager.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
#include "GameCore/AI/Operation/OperationConditionFunctions.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"

#include <atomic>
#include <cstdint>
#include <memory>
#include <vector>

namespace GameCore::AI {

enum class ValueHorizon : int { SHORT, STANDARD, LONG, UNITS, NUM_HORIZONS };

enum class InitializationState : int { UNINITIALIZED, INITIALIZING, INITIALIZED, UNINITIALIZING };

struct GlobalAi {
    FAutoArchiveClassContainer<GlobalAi> m_syncArchive{*this, "GlobalAI"};
private:
    using YieldValues = ::Types::Vector<FixedPoint, ::Types::LinearAlloc::Default<1, 0>>;
    FAutoVariable<YieldValues, GlobalAi> m_yieldAdvantage{"m_yieldAdvantage", m_syncArchive};
    FAutoVariable<YieldValues, GlobalAi> m_yieldError{"m_yieldError", m_syncArchive};
    FAutoVariable<unsigned int, GlobalAi> m_numStartingCities{"m_numStartingCities", m_syncArchive};
    FAutoVariable<int, GlobalAi> m_processingAis{"m_processingAis", m_syncArchive, 0};
    FAutoVariable<FixedPoint, GlobalAi> discount{"m_defaultAiDiscount", m_syncArchive, FixedPoint{2}};
    FAutoVariable<std::vector<int>, GlobalAi> horizons{"m_valueHorizons", m_syncArchive};
    FAutoVariable<MayhemTracker, GlobalAi> m_mayhemTracker{"m_mayhemTracker", m_syncArchive}; // 0x158
    FAutoVariable<Control::Factory, GlobalAi> m_controlFactory{"m_controlFactory", m_syncArchive};
public:
    UnitEfficiencyManager m_unitEfficiencies;
    GameEffectAnalyzer m_effectAnalyzer;
private:
    BoostSupportFunctions m_boostSupport;
public:
    DiplomaticSupport m_diplomaticSupport; // 0x318
private:
    CongressSupport m_congressSupport; // 0x368
public:
    Operation::OperationConditionFunctions m_operationsSupport;
private:
    VictorySupportFunctions m_victorySupport; // 0x3b8
    std::unique_ptr<DiplomaticActionEvaluators> m_diplomaticActionEvaluators; // 0x3e0
    EspionageManager m_espionageManager; // 0x3e8
    ReligiousManager m_religiousManager; // 0x408
public:
    // Uninitialize publishes state 3 before waiting for role readers.
    std::atomic<InitializationState> m_eState{InitializationState::UNINITIALIZED};
    Simulation::AiIndices indices;
    Simulation::AiJobList job_list;
    Platform::JobListHandle& m_aiJobList = job_list.handle;
    bool m_bJobsRunning{};
    bool m_bJobsReleasedGameCoreLock{};
    int& work_count = m_processingAis.m_value;
    // Values after speed adjustment at 0x20f6c40. An empty list means
    // the host has not supplied initialization state for valuation yet.
    FixedPoint& m_defaultAiDiscount = discount.m_value;
    std::vector<int>& m_valueHorizons = horizons.m_value;
    using ModList = ::Types::Vector<ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0>>;
    using ProjectModifiers = ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>>;
    using ImprovementModifiers = ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>>;
    using BuildingModifiers = ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>>;
    using UnitAbilityModifiers = ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>>;
    using DistrictModifiers = ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>>;

private:
    friend struct Lists::HandlerTest;
    // GlobalAi.h declaration order also controls reverse query destruction.
    Lists::Handler<int> m_favoredAgendaQuery;
    Lists::Handler<bool> m_favoredCivicQuery;
    Lists::Handler<bool> m_favoredPolicyQuery;
    Lists::Handler<int> m_favoredProjectQuery;
    Lists::Handler<int> m_favoredResolutionQuery;
    Lists::Handler<int> m_favoredDiscussionQuery;
    Lists::Handler<bool> m_favoredTechQuery;
    Lists::Handler<TriggeredTreeInfo> m_triggeredBehaviorTreesQuery;
    Lists::Handler<int> m_favoredWonderQuery;
    Lists::Handler<int> m_favoredDistrictQuery;
    Lists::Handler<int> m_favoredCommemorationsQuery;
    Lists::Handler<BoostSupport> m_techBoostSupportQuery;
    Lists::Handler<DiplomaticPreference> m_favoredAllianceQuery;
    Lists::Handler<int> m_favoredDiploActionQuery;
    Lists::Handler<CitySiteEvaluation> m_citySiteQuery;
    Lists::Handler<FixedPointT<8>> m_playerPseudoYieldBonusQuery;
    Lists::Handler<FixedPointT<8>> m_scoutUseQuery;
    Lists::Handler<FixedPointT<8>> m_playerYieldBonusQuery;
    Lists::Handler<FixedPointT<8>> m_playerYieldSensitivityQuery;
    Lists::Handler<FixedPointT<8>> m_unitPreferenceQuery;
    Lists::Handler<int> m_citySettlementQuery;
    Lists::Handler<int> m_citySpecializationQuery;
    Lists::Handler<int> m_homelandMoveQuery;
    Lists::Handler<int> m_savingsQuery;
    Lists::Handler<int> m_tacticalMoveQuery;
    Lists::Handler<int> m_operationsQuery;
    Lists::Handler<int> m_perWarOperationsQuery;
    Lists::Handler<int> m_unitPriorityQuery;
    Lists::Handler<int> m_victoryStrategyQuery;
    Lists::Handler<String::Basic> m_cityTriggersQuery;

public:
    // The game owns the analysis data until GlobalAi destruction, including
    // through Uninitialize. Destroy it before the analyzer registry.
    TreeModifierLists m_allianceModifiers[4]; // 0x2c60
    BuildingModifiers m_buildingModifiers; // 0x2cc0
private:
    TreeModifierLists m_commemorationModifiers; // 0x2cd8
    TreeModifierLists m_congressResolutionOptOneModifiers; // 0x2cf0
    TreeModifierLists m_congressResolutionOptTwoModifiers; // 0x2d08
public:
    DistrictModifiers m_districtModifiers; // 0x2d20
    TreeModifierLists m_governorModifiers; // 0x2d38
    TreeModifierLists m_governorPromotionModifiers; // 0x2d50
    ImprovementModifiers m_improvementModifiers; // 0x2d68
    TreeModifierLists m_playerModifiers; // 0x2d80
    TreeModifierLists m_policyModifiers; // 0x2d98
    ProjectModifiers m_projectModifiers; // 0x2db0
    UnitAbilityModifiers m_unitAbilityModifiers; // 0x2dc8

private:
    // Keep standalone signal endpoints alive even when the game stream resets first.
    std::shared_ptr<Message::ISignal> endpoints[9];
    Message::Handle combat, denouncement, nuclearLaunch, buildingPillage, districtPillage,
                    improvementPillage, playerDestruction, warDeclaration, playerIntroduction;
    void SubscribeEvents();
    void UnsubscribeEvents();
public:
    // Join outstanding workers before tearing down their shared AI state.
    Platform::JobSet m_aiJobs;
    [[nodiscard]] bool IsProcessingAi() const noexcept;

    Lists::Handler<BoostSupport>& GetTechBoostHandler();
    GameCore::AI::BoostSupportFunctions & GetBoostSupport();
    int GetHorizon(GameCore::AI::ValueHorizon horizon) const;
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetProjectModifierAnalyzers() const;
    const ProjectModifiers& GetProjectModifierAnalyzers() const;
    Lists::Handler<String::Basic>& GetCityEventHandler();
    unsigned int GetNumStartingCities() const;
    GameCore::AI::Control::Factory & GetControlFactory();
    void ProcessAi();
    void EndAiProcessing();
    // XP2 declaration 0x2037ae0
    const GameCore::AI::CongressSupport & GetCongressSupport() const;
    Lists::Handler<bool>& GetCivicsHandler();
    Lists::Handler<bool>& GetPoliciesHandler();
    Lists::Handler<int>& GetResolutionHandler();
    Lists::Handler<int>& GetDiscussionHandler();
    GameCore::AI::GameEffectAnalyzer & GetEffectAnalyzer();
    Lists::Handler<DiplomaticPreference>& GetAllianceHandler();
    Lists::Handler<int>& GetDiploActionHandler();
    GameCore::AI::DiplomaticActionEvaluators & GetDiplomaticActionEvaluators();
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetAllianceModifierAnalyzers(int allianceLevel) const;
    const TreeModifierLists& GetAllianceModifierAnalyzers(int allianceLevel) const;
    const GameCore::AI::DiplomaticSupport & GetDiplomaticSupport() const;
    Lists::Handler<int>& GetSavingsHandler();
    GameCore::AI::EspionageManager & GetEspionageManager();
    void Write(Serialization::OStream & stream) const;
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x20f59a0
    GlobalAi();
    // XP2 declaration 0x20f6760
    ~GlobalAi();
    void Initialize();
    void OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason);
    void InitArchive();
    void InitializeAiSystems();
    void InitializeAnalyzers();
    void InitializeModifierAnalyzers();
    void Uninitialize();
    void WaitForJobs();
    void InitializeFromStartPositions();
    void InitializePostLoad();
    GameCore::FixedPoint GetAverageYield(GameCore::YieldTypes yield) const;
    GameCore::FixedPoint GetAverageYieldError(GameCore::YieldTypes yield) const;
    void SubmitJob(Platform::Job & job, const char * jobName);
    void RunJobs();
    bool AreJobsRunning() const;
private:
    int m_barbarianLeader = -1;
public:
    static bool HasAiPersonality(const GameCore::Player::Instance * player);
    static GameCore::LeaderTypes GetLeaderType(const GameCore::Player::Instance * player);
    // XP2 declaration 0x20fb190
    static GameCore::AgendaTypes GetHistoricalAgenda(const GameCore::Player::Instance * player);
    static const GameCore::AI::GlobalAi & Get();
    static const GameCore::AI::GlobalAi & Get(const GameCore::Game::IInstance * pkGame);
    // XP2 declaration 0x20fb220
    static GameCore::AI::GlobalAi & Edit();
    // XP2 declaration 0x20fb230
    static GameCore::AI::GlobalAi & Edit(GameCore::Game::IInstance * pkGame);
    static bool IsInstanced();
    static bool IsInstanced(const GameCore::Game::IInstance * pkGame);
    // XP2 declaration 0x2118e40
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetGovernorModifierAnalyzers() const;
    const TreeModifierLists& GetGovernorModifierAnalyzers() const;
    // XP2 declaration 0x2118f90
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetGovernorPromotionModifierAnalyzers() const;
    const TreeModifierLists& GetGovernorPromotionModifierAnalyzers() const;
    Lists::Handler<int>& GetWondersHandler();
    Lists::Handler<int>& GetDistrictsHandler();
    Lists::Handler<int>& GetCitySpecializationHandler();
    Lists::Handler<CitySiteEvaluation>& GetCitySiteHandler();
    Lists::Handler<int>& GetAgendaHandler();
    Lists::Handler<int>& GetCommemorationsHandler();
    Lists::Handler<int>& GetCitySettlementHandler();
    Lists::Handler<int>& GetUnitPriorityHandler();
    Lists::Handler<FixedPointT<8>>& GetYieldBonusHandler();
    Lists::Handler<FixedPointT<8>>& GetYieldSensitivityHandler();
    Lists::Handler<FixedPointT<8>>& GetPseudoYieldBonusHandler();
    Lists::Handler<int>& GetProjectsHandler();
    // XP2 declaration 0x2127d20
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCommemorationModifierAnalyzers() const;
    const TreeModifierLists& GetCommemorationModifierAnalyzers() const;
    FixedPointT<8> GetDefaultAiDiscount() const;
    Lists::Handler<int>& GetOperationsHandler();
    Lists::Handler<int>& GetPerWarOperationsHandler();
    Lists::Handler<FixedPointT<8>>& GetUnitPreferenceHandler();
    Lists::Handler<FixedPointT<8>>& GetScoutUseHandler();
    Lists::Handler<int>& GetTacticsMoveHandler();
    Lists::Handler<int>& GetHomelandMoveHandler();
    GameCore::AI::Operation::OperationConditionFunctions & GetOperationsSupport();
    GameCore::AI::ReligiousManager & GetReligiousManager();
    Lists::Handler<bool>& GetTechsHandler();
    const GameCore::AI::UnitEfficiencyManager & GetUnitEfficiencyManager() const;
    bool IsInitialized() const;
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetBuildingModifierAnalyzers() const;
    const BuildingModifiers& GetBuildingModifierAnalyzers() const;
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetDistrictModifierAnalyzers() const;
    const DistrictModifiers& GetDistrictModifierAnalyzers() const;
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetImprovementModifierAnalyzers() const;
    const ImprovementModifiers& GetImprovementModifierAnalyzers() const;
    // XP2 declaration 0x21d6210
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCongressResolutionOptionOneModifierAnalyzers() const;
    const TreeModifierLists& GetCongressResolutionOptionOneModifierAnalyzers() const;
    // XP2 declaration 0x21d6220
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCongressResolutionOptionTwoModifierAnalyzers() const;
    const TreeModifierLists& GetCongressResolutionOptionTwoModifierAnalyzers() const;
    // XP2 declaration 0x21d6310
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetPolicyModifierAnalyzers() const;
    const TreeModifierLists& GetPolicyModifierAnalyzers() const;
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetUnitAbilityModifierAnalyzers() const;
    const UnitAbilityModifiers& GetUnitAbilityModifierAnalyzers() const;
    GameCore::AI::VictorySupportFunctions & GetVictorySupport();
    Lists::Handler<int>& GetVictoryStrategyHandler();
    Lists::Handler<TriggeredTreeInfo>& GetTriggeredTreesHandler();
    GameCore::AI::MayhemTracker & GetMayhemTracker();
};

} // namespace GameCore::AI

#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class DiplomaticActionEvaluators; }
namespace GameCore::AI { struct ModifierAnalyzer; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace Platform { class Job; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/BoostSupportFunctions.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/CongressSupport.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/DiplomaticPreference.hpp"
#include "GameCore/AI/DiplomaticSupport.hpp"
#include "GameCore/AI/EspionageManager.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/InitializationState.hpp"
#include "GameCore/AI/Lists/Handler.hpp"
#include "GameCore/AI/MayhemTracker.hpp"
#include "GameCore/AI/Operation/OperationConditionFunctions.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
#include "GameCore/AI/TriggeredTreeInfo.hpp"
#include "GameCore/AI/UnitEfficiencyManager.hpp"
#include "GameCore/AI/ValueHorizon.hpp"
#include "GameCore/AI/VictorySupportFunctions.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/LeaderTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerIntroductionTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Platform/JobListHandle.hpp"
#include "Platform/JobSet.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI { class GlobalAi; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::GlobalAi &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::GlobalAi &);
}

namespace GameCore::AI {

class GlobalAi {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::GlobalAi &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::GlobalAi &);
    FAutoArchiveClassContainer<GameCore::AI::GlobalAi> m_syncArchive;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GlobalAi> m_yieldAdvantage;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GlobalAi> m_yieldError;
    FAutoVariable<unsigned int, GameCore::AI::GlobalAi> m_numStartingCities;
    FAutoVariable<int, GameCore::AI::GlobalAi> m_processingAis;
    FAutoVariable<FixedPointT<8>, GameCore::AI::GlobalAi> m_defaultAiDiscount;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::GlobalAi> m_valueHorizons;
    FAutoVariable<GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi> m_mayhemTracker;
    FAutoVariable<GameCore::AI::Control::Factory, GameCore::AI::GlobalAi> m_controlFactory;
    GameCore::AI::UnitEfficiencyManager m_unitEfficiencies;
    GameCore::AI::GameEffectAnalyzer m_gameEffectsAnalyzer;
    GameCore::AI::BoostSupportFunctions m_boostSupport;
    GameCore::AI::DiplomaticSupport m_diplomaticSupport;
    GameCore::AI::CongressSupport m_congressSupport;
    GameCore::AI::Operation::OperationConditionFunctions m_operationsSupport;
    GameCore::AI::VictorySupportFunctions m_victorySupport;
    std::unique_ptr<GameCore::AI::DiplomaticActionEvaluators, std::default_delete<GameCore::AI::DiplomaticActionEvaluators> > m_diplomaticActionEvaluators;
    GameCore::AI::EspionageManager m_espionageManager;
    GameCore::AI::ReligiousManager m_religiousManager;
    ::Platform::JobSet m_aiJobs;
    ::Platform::JobListHandle m_aiJobList;
    GameCore::AI::Lists::Handler<int> m_favoredAgendaQuery;
    GameCore::AI::Lists::Handler<bool> m_favoredCivicQuery;
    GameCore::AI::Lists::Handler<bool> m_favoredPolicyQuery;
    GameCore::AI::Lists::Handler<int> m_favoredProjectQuery;
    GameCore::AI::Lists::Handler<int> m_favoredResolutionQuery;
    GameCore::AI::Lists::Handler<int> m_favoredDiscussionQuery;
    GameCore::AI::Lists::Handler<bool> m_favoredTechQuery;
    GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo> m_triggeredBehaviorTreesQuery;
    GameCore::AI::Lists::Handler<int> m_favoredWonderQuery;
    GameCore::AI::Lists::Handler<int> m_favoredDistrictQuery;
    GameCore::AI::Lists::Handler<int> m_favoredCommemorationsQuery;
    GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport> m_techBoostSupportQuery;
    GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference> m_favoredAllianceQuery;
    GameCore::AI::Lists::Handler<int> m_favoredDiploActionQuery;
    GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation> m_citySiteQuery;
    GameCore::AI::Lists::Handler<FixedPointT<8> > m_playerPseudoYieldBonusQuery;
    GameCore::AI::Lists::Handler<FixedPointT<8> > m_scoutUseQuery;
    GameCore::AI::Lists::Handler<FixedPointT<8> > m_playerYieldBonusQuery;
    GameCore::AI::Lists::Handler<FixedPointT<8> > m_playerYieldSensitivityQuery;
    GameCore::AI::Lists::Handler<FixedPointT<8> > m_unitPreferenceQuery;
    GameCore::AI::Lists::Handler<int> m_citySettlementQuery;
    GameCore::AI::Lists::Handler<int> m_citySpecializationQuery;
    GameCore::AI::Lists::Handler<int> m_homelandMoveQuery;
    GameCore::AI::Lists::Handler<int> m_savingsQuery;
    GameCore::AI::Lists::Handler<int> m_tacticalMoveQuery;
    GameCore::AI::Lists::Handler<int> m_operationsQuery;
    GameCore::AI::Lists::Handler<int> m_perWarOperationsQuery;
    GameCore::AI::Lists::Handler<int> m_unitPriorityQuery;
    GameCore::AI::Lists::Handler<int> m_victoryStrategyQuery;
    GameCore::AI::Lists::Handler<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_cityTriggersQuery;
    static const int NUM_ALLIANCE_LEVELS = 4;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_allianceModifiers[4];
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_buildingModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_commemorationModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_congressResolutionOptOneModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_congressResolutionOptTwoModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_districtModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_governorModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_governorPromotionModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_improvementModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_playerModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_policyModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_projectModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_unitAbilityModifiers;
    GameCore::Message::Handle m_combatHandle;
    GameCore::Message::Handle m_denounceHandle;
    GameCore::Message::Handle m_nuclearLaunchHandle;
    GameCore::Message::Handle m_buildingPillageHandle;
    GameCore::Message::Handle m_districtPillageHandle;
    GameCore::Message::Handle m_pillageHandle;
    GameCore::Message::Handle m_playerLostHandle;
    GameCore::Message::Handle m_warHandle;
    GameCore::Message::Handle m_playerIntroducedHandle;
    GameCore::AI::InitializationState m_eState;
    bool m_bJobsRunning;
    bool m_bJobsReleasedGameCoreLock;
    static int s_barbarianLeader;
public:
    // XP2 declaration 0x20f59a0
    GlobalAi();
    // XP2 declaration 0x20f6760
    ~GlobalAi() = default;
    // XP2 declaration 0x20f6b10
    void Initialize();
    // XP2 declaration 0x20f9a10
    void InitializeAiSystems();
    // XP2 declaration 0x20fa820
    void Uninitialize();
    // XP2 declaration 0x20faa70
    void InitializeFromStartPositions();
    // XP2 declaration 0x20fafb0
    void InitializePostLoad();
    // XP2 declaration 0x20f9a30
    void InitializeAnalyzers();
    // XP2 declaration 0x20fafc0
    GameCore::FixedPoint GetAverageYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x20faff0
    GameCore::FixedPoint GetAverageYieldError(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x1fe5720
    uint GetNumStartingCities() const;
    // XP2 declaration 0x2020cb0
    void ProcessAi();
    // XP2 declaration 0x2020e80
    void EndAiProcessing();
    // XP2 declaration 0x2667960
    bool IsProcessingAi() const;
    // XP2 declaration 0x20fb020
    void SubmitJob(::Platform::Job & job, const char * jobName);
    // XP2 declaration 0x20fb070
    void RunJobs();
    // XP2 declaration 0x20faa30
    void WaitForJobs();
    // XP2 declaration 0x20fb0c0
    bool AreJobsRunning() const;
    GameCore::AI::InitializationState GetState() const;
    // XP2 declaration 0x21c14b0
    bool IsInitialized() const;
    // XP2 declaration 0x203af60
    GameCore::AI::GameEffectAnalyzer & GetEffectAnalyzer();
    // XP2 declaration 0x28e1440
    GameCore::AI::MayhemTracker & GetMayhemTracker();
    // XP2 declaration 0x21c1230
    const GameCore::AI::UnitEfficiencyManager & GetUnitEfficiencyManager() const;
    // XP2 declaration 0x201cd20
    GameCore::AI::Control::Factory & GetControlFactory();
    // XP2 declaration 0x1fcc610
    GameCore::AI::BoostSupportFunctions & GetBoostSupport();
    // XP2 declaration 0x2096830
    const GameCore::AI::DiplomaticSupport & GetDiplomaticSupport() const;
    // XP2 declaration 0x2037ae0
    const GameCore::AI::CongressSupport & GetCongressSupport() const;
    // XP2 declaration 0x21664a0
    GameCore::AI::Operation::OperationConditionFunctions & GetOperationsSupport();
    // XP2 declaration 0x21dd450
    GameCore::AI::VictorySupportFunctions & GetVictorySupport();
    // XP2 declaration 0x208e540
    GameCore::AI::DiplomaticActionEvaluators & GetDiplomaticActionEvaluators();
    // XP2 declaration 0x2127fd0
    GameCore::FixedPoint GetDefaultAiDiscount() const;
    // XP2 declaration 0x1fcc8e0
    int GetHorizon(GameCore::AI::ValueHorizon horizon) const;
    // XP2 declaration 0x20fb0d0
    static bool HasAiPersonality(const GameCore::Player::Instance * player);
    // XP2 declaration 0x20fb0f0
    static GameCore::LeaderTypes GetLeaderType(const GameCore::Player::Instance * player);
    // XP2 declaration 0x20fb190
    static GameCore::AgendaTypes GetHistoricalAgenda(const GameCore::Player::Instance * player);
    // XP2 declaration 0x21272d0
    GameCore::AI::Lists::Handler<int> & GetAgendaHandler();
    // XP2 declaration 0x203a900
    GameCore::AI::Lists::Handler<bool> & GetCivicsHandler();
    // XP2 declaration 0x203a910
    GameCore::AI::Lists::Handler<bool> & GetPoliciesHandler();
    // XP2 declaration 0x2127340
    GameCore::AI::Lists::Handler<int> & GetProjectsHandler();
    // XP2 declaration 0x203a920
    GameCore::AI::Lists::Handler<int> & GetResolutionHandler();
    // XP2 declaration 0x203a930
    GameCore::AI::Lists::Handler<int> & GetDiscussionHandler();
    // XP2 declaration 0x218a100
    GameCore::AI::Lists::Handler<bool> & GetTechsHandler();
    // XP2 declaration 0x21ddad0
    GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo> & GetTriggeredTreesHandler();
    // XP2 declaration 0x1fcc340
    GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport> & GetTechBoostHandler();
    // XP2 declaration 0x2126540
    GameCore::AI::Lists::Handler<int> & GetWondersHandler();
    // XP2 declaration 0x2126550
    GameCore::AI::Lists::Handler<int> & GetDistrictsHandler();
    // XP2 declaration 0x21272e0
    GameCore::AI::Lists::Handler<int> & GetCommemorationsHandler();
    // XP2 declaration 0x206e310
    GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference> & GetAllianceHandler();
    // XP2 declaration 0x206e320
    GameCore::AI::Lists::Handler<int> & GetDiploActionHandler();
    // XP2 declaration 0x2126570
    GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation> & GetCitySiteHandler();
    // XP2 declaration 0x2127330
    GameCore::AI::Lists::Handler<FixedPointT<8> > & GetPseudoYieldBonusHandler();
    // XP2 declaration 0x214f650
    GameCore::AI::Lists::Handler<FixedPointT<8> > & GetScoutUseHandler();
    // XP2 declaration 0x2127310
    GameCore::AI::Lists::Handler<FixedPointT<8> > & GetYieldBonusHandler();
    // XP2 declaration 0x2127320
    GameCore::AI::Lists::Handler<FixedPointT<8> > & GetYieldSensitivityHandler();
    // XP2 declaration 0x214f640
    GameCore::AI::Lists::Handler<FixedPointT<8> > & GetUnitPreferenceHandler();
    // XP2 declaration 0x21272f0
    GameCore::AI::Lists::Handler<int> & GetCitySettlementHandler();
    // XP2 declaration 0x2126560
    GameCore::AI::Lists::Handler<int> & GetCitySpecializationHandler();
    // XP2 declaration 0x215aa00
    GameCore::AI::Lists::Handler<int> & GetHomelandMoveHandler();
    // XP2 declaration 0x20a8a90
    GameCore::AI::Lists::Handler<int> & GetSavingsHandler();
    // XP2 declaration 0x215a9f0
    GameCore::AI::Lists::Handler<int> & GetTacticsMoveHandler();
    // XP2 declaration 0x214f620
    GameCore::AI::Lists::Handler<int> & GetOperationsHandler();
    // XP2 declaration 0x214f630
    GameCore::AI::Lists::Handler<int> & GetPerWarOperationsHandler();
    // XP2 declaration 0x2127300
    GameCore::AI::Lists::Handler<int> & GetUnitPriorityHandler();
    // XP2 declaration 0x21dd530
    GameCore::AI::Lists::Handler<int> & GetVictoryStrategyHandler();
    // XP2 declaration 0x1fe4270
    GameCore::AI::Lists::Handler<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > & GetCityEventHandler();
    // XP2 declaration 0x20b9ee0
    GameCore::AI::EspionageManager & GetEspionageManager();
    const GameCore::AI::EspionageManager & GetEspionageManager() const;
    // XP2 declaration 0x2183450
    GameCore::AI::ReligiousManager & GetReligiousManager();
    const GameCore::AI::ReligiousManager & GetReligiousManager() const;
    // XP2 declaration 0x208ebb0
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetAllianceModifierAnalyzers(int allianceLevel) const;
    // XP2 declaration 0x21d5230
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetBuildingModifierAnalyzers() const;
    // XP2 declaration 0x2127d20
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetCommemorationModifierAnalyzers() const;
    // XP2 declaration 0x21d6210
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetCongressResolutionOptionOneModifierAnalyzers() const;
    // XP2 declaration 0x21d6220
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetCongressResolutionOptionTwoModifierAnalyzers() const;
    // XP2 declaration 0x21d5700
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetDistrictModifierAnalyzers() const;
    // XP2 declaration 0x2118e40
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetGovernorModifierAnalyzers() const;
    // XP2 declaration 0x2118f90
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetGovernorPromotionModifierAnalyzers() const;
    // XP2 declaration 0x21d5d60
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetImprovementModifierAnalyzers() const;
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetPlayerModifierAnalyzers() const;
    // XP2 declaration 0x21d6310
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetPolicyModifierAnalyzers() const;
    // XP2 declaration 0x1fe2740
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetProjectModifierAnalyzers() const;
    // XP2 declaration 0x21d63b0
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetUnitAbilityModifierAnalyzers() const;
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
private:
    // XP2 declaration 0x20f99d0
    void InitArchive();
    // XP2 declaration 0x20f42d0
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x20f41d0
    void Write(::Serialization::OStream & stream) const;
    // XP2 declaration 0x20f9a40
    void InitializeModifierAnalyzers();
    // XP2 declaration 0x20f8560
    void OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason);
};

} // namespace GameCore::AI

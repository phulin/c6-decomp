#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "Types/VectorLifetime.inl"

#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/BehaviorTree/Functions.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/Lists/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "Platform/Job.hpp"
#include "Platform/JobID.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace Platform {

class JobManager {
public:
    static void PushJobOntoList(JobListHandle, Job *, JobSet *, JobID);
    static void SpawnList(JobListHandle);
};

} // namespace Platform

// Linux XP2 RVA 0x20fafb0
void GameCore::AI::GlobalAi::InitializePostLoad() {
}

// Linux XP2 RVA 0x20fb0c0
bool GameCore::AI::GlobalAi::AreJobsRunning() const {
    return m_bJobsRunning;
}

namespace GameCore::AI {

int GlobalAi::s_barbarianLeader = -1;

// Linux XP2 RVA 0x1fe5720
uint GlobalAi::GetNumStartingCities() const {
    return m_numStartingCities.get();
}

// Linux XP2 RVA 0x1fcc8e0
int GlobalAi::GetHorizon(ValueHorizon horizon) const {
    return m_valueHorizons.get()[static_cast<unsigned long>(static_cast<int>(horizon))];
}

// Linux XP2 RVA 0x2127fd0
GameCore::FixedPoint GlobalAi::GetDefaultAiDiscount() const {
    return m_defaultAiDiscount.get();
}

// Linux XP2 RVA 0x20faff0
GameCore::FixedPoint GlobalAi::GetAverageYieldError(GameCore::YieldTypes yield) const {
    return m_yieldError.get()[static_cast<unsigned long>(static_cast<int>(yield))];
}

// Linux XP2 RVA 0x20fafc0
GameCore::FixedPoint GlobalAi::GetAverageYield(GameCore::YieldTypes yield) const {
    return m_yieldAdvantage.get()[static_cast<unsigned long>(static_cast<int>(yield))];
}

// Linux XP2 RVA 0x20faa30
void GlobalAi::WaitForJobs() {
    m_aiJobs.Wait(nullptr, 0);
    m_bJobsRunning = false;
    if (m_bJobsReleasedGameCoreLock) {
        Context::Globals::GetEngineUtility()->GetGameCoreLock();
    }
    m_bJobsReleasedGameCoreLock = false;
}

// Linux XP2 RVA 0x20fb070
void GlobalAi::RunJobs() {
    if (!m_bJobsRunning) {
        m_bJobsReleasedGameCoreLock = Context::Globals::GetEngineUtility()->HasGameCoreLock();
        if (m_bJobsReleasedGameCoreLock) {
            Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        }
        m_bJobsRunning = true;
    }
    Platform::JobManager::SpawnList(m_aiJobList);
}

// Linux XP2 RVA 0x20fb020
void GlobalAi::SubmitJob(Platform::Job & job, const char * jobName) {
    const Platform::JobListHandle jobList = m_aiJobList;
    Platform::JobSet * pkJobSet = &m_aiJobs;
    Platform::JobID jobID(jobName, 31);
    Platform::JobManager::PushJobOntoList(jobList, &job, pkJobSet, jobID);
}

// Linux XP2 RVA 0x20fb0f0
GameCore::LeaderTypes GlobalAi::GetLeaderType(const GameCore::Player::Instance * player) {
    if (player->IsBarbarian()) {
        if (s_barbarianLeader < 0) {
            const GameCore::Definition::LeaderCollection & leaders = Definitions::GetLeaderDefinitions();
            for (auto it = leaders.begin(); it != leaders.end(); ++it) {
                if ((*it)->IsIsBarbarianLeader()) {
                    s_barbarianLeader = (*it)->GetCollectionIndex();
                    break;
                }
            }
        }
        return static_cast<GameCore::LeaderTypes>(s_barbarianLeader);
    }

    const GameCore::Configuration::Player::Instance & kConfig =
        Context::Globals::GetConfiguration()->GetPlayerConfiguration(
            static_cast<unsigned int>(player->GetID()));
    GameCore::LeaderTypes eLeaderType = kConfig.GetLeaderTypeID();
    return Types::GetIndex(eLeaderType);
}

// Linux XP2 RVA 0x1fcc340
GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport> & GlobalAi::GetTechBoostHandler() {
    return m_techBoostSupportQuery;
}

// Linux XP2 RVA 0x1fcc610
GameCore::AI::BoostSupportFunctions & GlobalAi::GetBoostSupport() {
    return m_boostSupport;
}

// Linux XP2 RVA 0x1fe2740
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetProjectModifierAnalyzers() const {
    return m_projectModifiers;
}

// Linux XP2 RVA 0x2037ae0
const GameCore::AI::CongressSupport & GlobalAi::GetCongressSupport() const {
    return m_congressSupport;
}

// Linux XP2 RVA 0x203a900
GameCore::AI::Lists::Handler<bool> & GlobalAi::GetCivicsHandler() {
    return m_favoredCivicQuery;
}

// Linux XP2 RVA 0x203a910
GameCore::AI::Lists::Handler<bool> & GlobalAi::GetPoliciesHandler() {
    return m_favoredPolicyQuery;
}

// Linux XP2 RVA 0x203a920
GameCore::AI::Lists::Handler<int> & GlobalAi::GetResolutionHandler() {
    return m_favoredResolutionQuery;
}

// Linux XP2 RVA 0x203a930
GameCore::AI::Lists::Handler<int> & GlobalAi::GetDiscussionHandler() {
    return m_favoredDiscussionQuery;
}

// Linux XP2 RVA 0x206e310
GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference> & GlobalAi::GetAllianceHandler() {
    return m_favoredAllianceQuery;
}

// Linux XP2 RVA 0x206e320
GameCore::AI::Lists::Handler<int> & GlobalAi::GetDiploActionHandler() {
    return m_favoredDiploActionQuery;
}

// Linux XP2 RVA 0x208e540
GameCore::AI::DiplomaticActionEvaluators & GlobalAi::GetDiplomaticActionEvaluators() {
    return *m_diplomaticActionEvaluators;
}

// Linux XP2 RVA 0x208ebb0
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetAllianceModifierAnalyzers(int allianceLevel) const {
    return m_allianceModifiers[allianceLevel];
}

// Linux XP2 RVA 0x2096830
const GameCore::AI::DiplomaticSupport & GlobalAi::GetDiplomaticSupport() const {
    return m_diplomaticSupport;
}

// Linux XP2 RVA 0x20a8a90
GameCore::AI::Lists::Handler<int> & GlobalAi::GetSavingsHandler() {
    return m_savingsQuery;
}

// Linux XP2 RVA 0x20b9ee0
GameCore::AI::EspionageManager & GlobalAi::GetEspionageManager() {
    return m_espionageManager;
}

// Linux XP2 RVA 0x20f99d0
void GlobalAi::InitArchive() {
    m_syncArchive.SetID(Player::ComponentID{PlayerTypes{-1}, 0, Player::ComponentID::AI_GLOBALAI}.GetBits());
}

// Linux XP2 RVA 0x20f9a10
void GlobalAi::InitializeAiSystems() {
    m_espionageManager.Initialize();
    m_religiousManager.Initialize();
}

// Linux XP2 RVA 0x20f9a30
void GlobalAi::InitializeAnalyzers() {
    InitializeModifierAnalyzers();
}

// Linux XP2 RVA 0x20fb200
const GameCore::AI::GlobalAi & GlobalAi::Get() {
    const GameCore::Game::Instance & game = GameCore::Game::Instance::Get();
    return game.GetGlobalAi();
}

// Linux XP2 RVA 0x20fb240
bool GlobalAi::IsInstanced() {
    if (!GameCore::Game::Instance::IsInstanced()) {
        return false;
    }
    const GameCore::Game::Instance & game = GameCore::Game::Instance::Get();
    return game.HasGlobalAi();
}

// Linux XP2 RVA 0x2118e40
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetGovernorModifierAnalyzers() const {
    return m_governorModifiers;
}

// Linux XP2 RVA 0x2118f90
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetGovernorPromotionModifierAnalyzers() const {
    return m_governorPromotionModifiers;
}

// Linux XP2 RVA 0x2126540
GameCore::AI::Lists::Handler<int> & GlobalAi::GetWondersHandler() {
    return m_favoredWonderQuery;
}

// Linux XP2 RVA 0x2126550
GameCore::AI::Lists::Handler<int> & GlobalAi::GetDistrictsHandler() {
    return m_favoredDistrictQuery;
}

// Linux XP2 RVA 0x2126560
GameCore::AI::Lists::Handler<int> & GlobalAi::GetCitySpecializationHandler() {
    return m_citySpecializationQuery;
}

// Linux XP2 RVA 0x2126570
GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation> & GlobalAi::GetCitySiteHandler() {
    return m_citySiteQuery;
}

// Linux XP2 RVA 0x21272d0
GameCore::AI::Lists::Handler<int> & GlobalAi::GetAgendaHandler() {
    return m_favoredAgendaQuery;
}

// Linux XP2 RVA 0x21272e0
GameCore::AI::Lists::Handler<int> & GlobalAi::GetCommemorationsHandler() {
    return m_favoredCommemorationsQuery;
}

// Linux XP2 RVA 0x21272f0
GameCore::AI::Lists::Handler<int> & GlobalAi::GetCitySettlementHandler() {
    return m_citySettlementQuery;
}

// Linux XP2 RVA 0x2127300
GameCore::AI::Lists::Handler<int> & GlobalAi::GetUnitPriorityHandler() {
    return m_unitPriorityQuery;
}

// Linux XP2 RVA 0x2127310
GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetYieldBonusHandler() {
    return m_playerYieldBonusQuery;
}

// Linux XP2 RVA 0x2127320
GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetYieldSensitivityHandler() {
    return m_playerYieldSensitivityQuery;
}

// Linux XP2 RVA 0x2127330
GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetPseudoYieldBonusHandler() {
    return m_playerPseudoYieldBonusQuery;
}

// Linux XP2 RVA 0x2127340
GameCore::AI::Lists::Handler<int> & GlobalAi::GetProjectsHandler() {
    return m_favoredProjectQuery;
}

// Linux XP2 RVA 0x2127d20
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetCommemorationModifierAnalyzers() const {
    return m_commemorationModifiers;
}

// Linux XP2 RVA 0x214f620
GameCore::AI::Lists::Handler<int> & GlobalAi::GetOperationsHandler() {
    return m_operationsQuery;
}

// Linux XP2 RVA 0x214f630
GameCore::AI::Lists::Handler<int> & GlobalAi::GetPerWarOperationsHandler() {
    return m_perWarOperationsQuery;
}

// Linux XP2 RVA 0x214f640
GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetUnitPreferenceHandler() {
    return m_unitPreferenceQuery;
}

// Linux XP2 RVA 0x214f650
GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetScoutUseHandler() {
    return m_scoutUseQuery;
}

// Linux XP2 RVA 0x215a9f0
GameCore::AI::Lists::Handler<int> & GlobalAi::GetTacticsMoveHandler() {
    return m_tacticalMoveQuery;
}

// Linux XP2 RVA 0x215aa00
GameCore::AI::Lists::Handler<int> & GlobalAi::GetHomelandMoveHandler() {
    return m_homelandMoveQuery;
}

// Linux XP2 RVA 0x21664a0
GameCore::AI::Operation::OperationConditionFunctions & GlobalAi::GetOperationsSupport() {
    return m_operationsSupport;
}

// Linux XP2 RVA 0x2183450
GameCore::AI::ReligiousManager & GlobalAi::GetReligiousManager() {
    return m_religiousManager;
}

// Linux XP2 RVA 0x218a100
GameCore::AI::Lists::Handler<bool> & GlobalAi::GetTechsHandler() {
    return m_favoredTechQuery;
}

// Linux XP2 RVA 0x21c1230
const GameCore::AI::UnitEfficiencyManager & GlobalAi::GetUnitEfficiencyManager() const {
    return m_unitEfficiencies;
}

// Linux XP2 RVA 0x21c14b0
bool GlobalAi::IsInitialized() const {
    return m_eState == InitializationState::INITIALIZED;
}

// Linux XP2 RVA 0x21d5230
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetBuildingModifierAnalyzers() const {
    return m_buildingModifiers;
}

// Linux XP2 RVA 0x21d5700
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetDistrictModifierAnalyzers() const {
    return m_districtModifiers;
}

// Linux XP2 RVA 0x21d5d60
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetImprovementModifierAnalyzers() const {
    return m_improvementModifiers;
}

// Linux XP2 RVA 0x21d6210
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetCongressResolutionOptionOneModifierAnalyzers() const {
    return m_congressResolutionOptOneModifiers;
}

// Linux XP2 RVA 0x21d6220
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetCongressResolutionOptionTwoModifierAnalyzers() const {
    return m_congressResolutionOptTwoModifiers;
}

// Linux XP2 RVA 0x21d6310
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetPolicyModifierAnalyzers() const {
    return m_policyModifiers;
}

// Linux XP2 RVA 0x21d63b0
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetUnitAbilityModifierAnalyzers() const {
    return m_unitAbilityModifiers;
}

// Linux XP2 RVA 0x21dd450
GameCore::AI::VictorySupportFunctions & GlobalAi::GetVictorySupport() {
    return m_victorySupport;
}

// Linux XP2 RVA 0x21dd530
GameCore::AI::Lists::Handler<int> & GlobalAi::GetVictoryStrategyHandler() {
    return m_victoryStrategyQuery;
}

// Linux XP2 RVA 0x21ddad0
GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo> & GlobalAi::GetTriggeredTreesHandler() {
    return m_triggeredBehaviorTreesQuery;
}

// Linux XP2 RVA 0x20f6760
GlobalAi::~GlobalAi() = default;

} // namespace GameCore::AI

// Linux XP2 RVA 0x203af60
GameCore::AI::GameEffectAnalyzer & GameCore::AI::GlobalAi::GetEffectAnalyzer() { return m_gameEffectsAnalyzer; }

// Linux XP2 RVA 0x1fe4270
GameCore::AI::Lists::Handler<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > & GameCore::AI::GlobalAi::GetCityEventHandler() { return m_cityTriggersQuery; }

namespace GameCore::AI {

// Linux XP2 RVA 0x20fb0d0
bool GlobalAi::HasAiPersonality(const GameCore::Player::Instance * player) {
    return player->IsBarbarian() || player->WasEverAlive();
}

// Linux XP2 RVA 0x20f8560
void GlobalAi::OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes) {
    if (!pkPlayer) return;
    m_espionageManager.OnPlayerIntroduced(pkPlayer->GetID());
    m_religiousManager.OnPlayerIntroduced(pkPlayer->GetID());
}

} // namespace GameCore::AI

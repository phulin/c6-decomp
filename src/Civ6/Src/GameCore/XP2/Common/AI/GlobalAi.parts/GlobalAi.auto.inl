#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.parts/Handler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
namespace GameCore::AI {
inline uint GlobalAi::GetNumStartingCities() const {
    return m_numStartingCities.get();
}
}
namespace GameCore::AI {
inline int GlobalAi::GetHorizon(ValueHorizon horizon) const {
    return m_valueHorizons.get()[static_cast<std::uint64_t>(static_cast<int>(horizon))];
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint GlobalAi::GetDefaultAiDiscount() const {
    return m_defaultAiDiscount.get();
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport> & GlobalAi::GetTechBoostHandler() {
    return m_techBoostSupportQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::BoostSupportFunctions & GlobalAi::GetBoostSupport() {
    return m_boostSupport;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<bool> & GlobalAi::GetCivicsHandler() {
    return m_favoredCivicQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<bool> & GlobalAi::GetPoliciesHandler() {
    return m_favoredPolicyQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetResolutionHandler() {
    return m_favoredResolutionQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetDiscussionHandler() {
    return m_favoredDiscussionQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference> & GlobalAi::GetAllianceHandler() {
    return m_favoredAllianceQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetDiploActionHandler() {
    return m_favoredDiploActionQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::DiplomaticActionEvaluators & GlobalAi::GetDiplomaticActionEvaluators() {
    return *m_diplomaticActionEvaluators;
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetAllianceModifierAnalyzers(int allianceLevel) const {
    return m_allianceModifiers[allianceLevel];
}
}
namespace GameCore::AI {
inline const GameCore::AI::DiplomaticSupport & GlobalAi::GetDiplomaticSupport() const {
    return m_diplomaticSupport;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetSavingsHandler() {
    return m_savingsQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::EspionageManager & GlobalAi::GetEspionageManager() {
    return m_espionageManager;
}
}
namespace GameCore::AI {
inline void GlobalAi::InitArchive() {
    m_syncArchive.SetID(Player::ComponentID{static_cast<PlayerTypes>(-1), 0, Player::ComponentID::AI_GLOBALAI}.GetBits());
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetGovernorModifierAnalyzers() const {
    return m_governorModifiers;
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetGovernorPromotionModifierAnalyzers() const {
    return m_governorPromotionModifiers;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetWondersHandler() {
    return m_favoredWonderQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetDistrictsHandler() {
    return m_favoredDistrictQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetCitySpecializationHandler() {
    return m_citySpecializationQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation> & GlobalAi::GetCitySiteHandler() {
    return m_citySiteQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetAgendaHandler() {
    return m_favoredAgendaQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetCommemorationsHandler() {
    return m_favoredCommemorationsQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetCitySettlementHandler() {
    return m_citySettlementQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetUnitPriorityHandler() {
    return m_unitPriorityQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetYieldBonusHandler() {
    return m_playerYieldBonusQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetYieldSensitivityHandler() {
    return m_playerYieldSensitivityQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetPseudoYieldBonusHandler() {
    return m_playerPseudoYieldBonusQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetProjectsHandler() {
    return m_favoredProjectQuery;
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetCommemorationModifierAnalyzers() const {
    return m_commemorationModifiers;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetOperationsHandler() {
    return m_operationsQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetPerWarOperationsHandler() {
    return m_perWarOperationsQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetUnitPreferenceHandler() {
    return m_unitPreferenceQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetScoutUseHandler() {
    return m_scoutUseQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetTacticsMoveHandler() {
    return m_tacticalMoveQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetHomelandMoveHandler() {
    return m_homelandMoveQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Operation::OperationConditionFunctions & GlobalAi::GetOperationsSupport() {
    return m_operationsSupport;
}
}
namespace GameCore::AI {
inline GameCore::AI::ReligiousManager & GlobalAi::GetReligiousManager() {
    return m_religiousManager;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<bool> & GlobalAi::GetTechsHandler() {
    return m_favoredTechQuery;
}
}
namespace GameCore::AI {
inline bool GlobalAi::IsInitialized() const {
    return m_eState == InitializationState::INITIALIZED;
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetBuildingModifierAnalyzers() const {
    return m_buildingModifiers;
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetDistrictModifierAnalyzers() const {
    return m_districtModifiers;
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetImprovementModifierAnalyzers() const {
    return m_improvementModifiers;
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetCongressResolutionOptionOneModifierAnalyzers() const {
    return m_congressResolutionOptOneModifiers;
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetCongressResolutionOptionTwoModifierAnalyzers() const {
    return m_congressResolutionOptTwoModifiers;
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetPolicyModifierAnalyzers() const {
    return m_policyModifiers;
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetUnitAbilityModifierAnalyzers() const {
    return m_unitAbilityModifiers;
}
}
namespace GameCore::AI {
inline GameCore::AI::VictorySupportFunctions & GlobalAi::GetVictorySupport() {
    return m_victorySupport;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<int> & GlobalAi::GetVictoryStrategyHandler() {
    return m_victoryStrategyQuery;
}
}
namespace GameCore::AI {
inline GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo> & GlobalAi::GetTriggeredTreesHandler() {
    return m_triggeredBehaviorTreesQuery;
}
}
namespace GameCore::AI {
inline bool GlobalAi::IsProcessingAi() const {
    return m_processingAis.get() > 0;
}
}
inline GameCore::AI::Lists::Handler<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > & GameCore::AI::GlobalAi::GetCityEventHandler() { return m_cityTriggersQuery; }
namespace GameCore::AI {
inline void GlobalAi::OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes) {
    if (!pkPlayer) return;
    m_espionageManager.OnPlayerIntroduced(pkPlayer->GetID());
    m_religiousManager.OnPlayerIntroduced(pkPlayer->GetID());
}
}
inline void GameCore::AI::GlobalAi::InitializePostLoad() {
}
inline bool GameCore::AI::GlobalAi::AreJobsRunning() const {
    return m_bJobsRunning;
}

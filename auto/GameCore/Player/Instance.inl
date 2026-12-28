#pragma once
#include "GameCore/Player/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Player/Heroes.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/CityManager.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Eras.inl"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/TurnManager.hpp"
#include "GameCore/Player/Quests.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/ComponentID.hpp"
namespace GameCore::Player {
inline GameCore::AI::Homeland & Instance::GetHomelandAI() {
    return *m_pkHomelandAI;
}
}
namespace GameCore::Player {
inline const GameCore::Player::WMDs & Instance::GetWMDs() const {
    return *m_pkWMDs;
}
}
namespace GameCore::Player {
inline GameCore::Player::WMDs & Instance::EditWMDs() {
    return *m_pkWMDs;
}
}
namespace GameCore::Player {
inline GameCore::Player::Heroes & Instance::EditHeroes() {
    return *m_pkHeroes;
}
}
namespace GameCore::Player {
inline GameCore::AI::Research & Instance::GetResearchAI() {
    return *m_pkResearchAI;
}
}
namespace GameCore::Player {
inline GameCore::AI::CityManager & Instance::GetCityManager() {
    return *m_pkCityAIManager;
}
}
namespace GameCore::Player {
inline const GameCore::AI::Research & Instance::GetResearchAI() const {
    return *m_pkResearchAI;
}
}
namespace GameCore::Player {
inline const GameCore::AI::Military & Instance::GetMilitaryAI() const {
    return *m_pkMilitaryAI;
}
}
namespace GameCore::Player {
inline GameCore::AI::Economic & Instance::GetEconomicAI() {
    return *m_pkEconomicAI;
}
}
namespace GameCore::Player {
inline GameCore::AI::Planning::Manager & Instance::EditUnitPlanning() {
    return *m_pkUnitPlanningManager;
}
}
namespace GameCore::Player {
inline GameCore::AI::Targets & Instance::EditTargets() {
    return *m_pkTargetingAI;
}
}
namespace GameCore::Player {
inline bool Instance::IsParticipant() const {
    return m_bWasEverAlive.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::GreatPeoplePoints & Instance::GetGreatPeoplePoints() const {
    return *m_pkGreatPeoplePoints;
}
}
namespace GameCore::Player {
inline const GameCore::AI::BehaviorTree::Manager & Instance::GetBehaviorTreeManager() const {
    return *m_pkBehaviorMonitor;
}
}
namespace GameCore::Player {
inline const GameCore::Player::StartingValues & Instance::GetStartingValues() {
    return m_kStartingValues;
}
}
namespace GameCore::Player {
inline bool Instance::WasEverAlive() const {
    return m_bWasEverAlive.get();
}
}
namespace GameCore::Player {
inline const ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0> > & Instance::GetAgendas() const {
    return m_aPlayerAgendas.get();
}
}
namespace GameCore::Player {
inline GameCore::Player::Trade & Instance::EditTrade() {
    return *m_pkTrade;
}
}
namespace GameCore::Player {
inline GameCore::Player::GreatPeoplePoints & Instance::EditGreatPeoplePoints() {
    return *m_pkGreatPeoplePoints;
}
}
namespace GameCore::Player {
inline void Instance::ChangeNumberOfModifiedCityTiles(int iModifier) {
    m_iModifiedTiles += iModifier;
}
}
namespace GameCore::Player {
inline const ::Data::TypedVariantMap & Instance::GetDynamicProperties() const {
    return m_kProperties.get();
}
}
namespace GameCore::Player {
inline void Instance::EditUnitModifiedDistrictPercent(int iChange) {
    m_iUnitModifiedDistrictPercent += iChange;
}
}
namespace GameCore::Player {
inline void Instance::EditUnitModifiedWonderPercent(int iChange) {
    m_iUnitModifiedWonderPercent += iChange;
}
}
namespace GameCore::Player {
inline void Instance::SetCombatAdjacency(bool bNewValue) {
    m_bMilitaryCombatAdjacency.edit() = bNewValue;
}
}
namespace GameCore::Player {
inline GameCore::Player::CulturalIdentity & Instance::EditCulturalIdentity() {
    return *m_pkCulturalIdentity;
}
}
namespace GameCore::Player {
inline void Instance::EditUnitModifiedProjectPercent(int iChange) {
    m_iUnitModifiedProjectPercent += iChange;
}
}
namespace GameCore::Player {
inline void Instance::ChangePillageDistrictModifiers(int iChange) {
    m_iModifiedPillageDistrict.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Instance::ChangePillageImprovementModifiers(int iChange) {
    m_iModifiedPillageImprovement.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Instance::SetDistrictAddNavalUnits(GameCore::DistrictTypes eDistrict) {
    m_aDistrictAddNavalUnit.edit().push_back(eDistrict);
}
}
namespace GameCore::Player {
inline void Instance::SetMoveCapitalDistrict(GameCore::DistrictTypes eDistrict) {
    m_eMoveCapitalDistrict = eDistrict;
}
}
namespace GameCore::Player {
inline void Instance::SetMoveCapitalProject(GameCore::ProjectTypes eProject) {
    m_eMoveCapitalProject = eProject;
}
}
namespace GameCore::Player {
inline void Instance::ChangeHealingFromDispersal(int iChange) {
    m_iHealingFromDispersal += iChange;
}
}
namespace GameCore::Player {
inline void Instance::ChangeTerrainWorkImpassable(int iDelta, GameCore::TerrainTypes eTerrain) {
    m_aTerrainWorkImpassable.edit()[static_cast<size_t>(eTerrain)] += iDelta;
}
}
namespace GameCore::Player {
inline void Instance::SetFoundForeignContinentCityAddUnitClasses(GameCore::UnitPromotionClassTypes eUnitClass) {
    m_aFoundForeignContinentCityAddUnitClass.edit().push_back(eUnitClass);
}
}
namespace GameCore::Player {
inline void Instance::ChangeIgnoreStrategicResourceLevied(int iChange) {
    m_iIgnoreStrategicResourceLevied += iChange;
}
}
namespace GameCore::Player {
inline bool Instance::HasCircumnavigatedWorld() const {
    return m_bCircumnavigatedWorld.get();
}
}
namespace GameCore::Player {
inline void Instance::ChangeFoundForeignContinentCityTradeRoute(int iChange) {
    m_iFoundForeignContinentCityAddTradeRoute += iChange;
}
}
namespace GameCore::Player {
inline void Instance::ChangeGoldenAgeAddTradeRoute(int iChange) {
    m_iGoldenAgeAddTradeRoute += iChange;
}
}
namespace GameCore::Player {
inline void Instance::ChangeModifiedLevyTokens(int iChange) {
    m_iModifiedLevyTokens += iChange;
}
}
namespace GameCore::Player {
inline GameCore::Player::Goody_Hut & Instance::EditGoodyHut() {
    return *m_pkGoodyHut;
}
}
namespace GameCore::Player {
inline GameCore::Player::StartingValues & Instance::EditStartingValues() {
    return m_kStartingValues;
}
}
namespace GameCore::Player {
inline GameCore::Player::Eras & Instance::EditEras() {
    return *m_pkEras;
}
}
namespace GameCore::Player {
inline int Instance::GetUnitModifiedWonderPercent() const {
    return m_iUnitModifiedWonderPercent.get();
}
}
namespace GameCore::Player {
inline int Instance::GetUnitModifiedDistrictPercent() const {
    return m_iUnitModifiedDistrictPercent.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::Formations & Instance::GetFormations() const {
    return *m_pkFormations;
}
}
namespace GameCore::Player {
inline GameCore::ProjectTypes Instance::GetMoveCapitalProject() const {
    return m_eMoveCapitalProject.get();
}
}
namespace GameCore::Player {
inline GameCore::DistrictTypes Instance::GetMoveCapitalDistict() const {
    return m_eMoveCapitalDistrict.get();
}
}
namespace GameCore::Player {
inline int Instance::GetNumberOfModifiedCityTiles() const {
    return m_iModifiedTiles.get();
}
}
namespace GameCore::Player {
inline int Instance::GetPillageDistrictModifiers() const {
    return m_iModifiedPillageDistrict.get();
}
}
namespace GameCore::Player {
inline int Instance::GetPillageImprovementModifiers() const {
    return m_iModifiedPillageImprovement.get();
}
}
namespace GameCore::Player {
inline GameCore::Player::NameManager & Instance::EditNameManager() {
    return *m_pkNameManager;
}
}
namespace GameCore::Player {
inline GameCore::Player::TurnManager & Instance::EditTurnManager() {
    return *m_pkTurnManager;
}
}
namespace GameCore::Player {
inline GameCore::Player::Quests & Instance::EditQuests() {
    return *m_pkQuests;
}
}
namespace GameCore::Player {
inline GameCore::Player::Improvements & Instance::EditImprovements() {
    return *m_pkImprovements;
}
}
namespace GameCore::Player {
inline const GameCore::Player::Goody_Hut & Instance::GetGoodyHut() const {
    return *m_pkGoodyHut;
}
}
namespace GameCore::Player {
inline const GameCore::Player::Quests & Instance::GetQuests() const {
    return *m_pkQuests;
}
}
namespace GameCore::Player {
inline void Instance::SetHasCircumnavigatedWorld(bool bValue) {
    m_bCircumnavigatedWorld = bValue;
}
}
namespace GameCore::Player {
inline bool Instance::HasCombatAdjacency() const {
    return m_bMilitaryCombatAdjacency.get();
}
}
namespace GameCore::Player {
inline bool Instance::GetIgnoreStrategicResourceLevied() const {
    return m_iIgnoreStrategicResourceLevied.get() > 0;
}
}
namespace GameCore::Player {
inline int Instance::GetUnitModifiedProjectPercent() const {
    return m_iUnitModifiedProjectPercent.get();
}
}
namespace GameCore::Player {
inline void Instance::SetModifiedGoody(GameCore::ImprovementTypes eBaseImprovement, GameCore::ImprovementTypes eGoodyHutImprovement) {
    m_goodyHutReplacements.edit()[static_cast<int>(eBaseImprovement)] = eGoodyHutImprovement;
}
}
namespace GameCore::Player {
inline void Instance::RemoveModifiedGoody(GameCore::ImprovementTypes eImprovement) {
    m_goodyHutReplacements.edit()[static_cast<int>(eImprovement)] = ImprovementTypes::NO_IMPROVEMENT;
}
}
namespace GameCore::Player {
inline GameCore::ImprovementTypes Instance::GetModifiedGoody(GameCore::ImprovementTypes eImprovement) const {
    return m_goodyHutReplacements.get()[static_cast<int>(eImprovement)];
}
}
namespace GameCore::Player {
inline GameCore::Player::PlayerID Instance::GetComponentID() const {
    return ComponentID(m_id.get(), 0, ComponentID::PLAYER);
}
}
inline bool GameCore::Player::Instance::IsTurnActive() const { return m_bIsTurnActive.get(); }
inline GameCore::HandicapTypes GameCore::Player::Instance::GetHandicap() const { return m_eHandicap.get(); }
inline int GameCore::Player::Instance::GetScoringScenario1() const { return m_iModifiedScoringScenario1.get(); }
inline int GameCore::Player::Instance::GetScoringScenario2() const { return m_iModifiedScoringScenario2.get(); }
inline int GameCore::Player::Instance::GetScoringScenario3() const { return m_iModifiedScoringScenario3.get(); }
inline int GameCore::Player::Instance::GetHealingFromDispersal() const { return m_iHealingFromDispersal.get(); }
namespace GameCore::Player {
inline bool Instance::GetTerrainWorkImpassable(TerrainTypes eTerrain) const {
    return m_aTerrainWorkImpassable.get()[static_cast<int>(eTerrain)] > 0;
}
}
namespace GameCore::Player {
inline void Instance::ChangeScoringScenario1(int iDelta) {
    m_iModifiedScoringScenario1 = static_cast<int>(
        static_cast<uint>(m_iModifiedScoringScenario1.get()) + iDelta);
}
}
namespace GameCore::Player {
inline void Instance::ChangeScoringScenario2(int iDelta) {
    m_iModifiedScoringScenario2 = static_cast<int>(
        static_cast<uint>(m_iModifiedScoringScenario2.get()) + iDelta);
}
}
namespace GameCore::Player {
inline void Instance::ChangeScoringScenario3(int iDelta) {
    m_iModifiedScoringScenario3 = static_cast<int>(
        static_cast<uint>(m_iModifiedScoringScenario3.get()) + iDelta);
}
}
namespace GameCore::Player {
inline const GameCore::AI::Economic & Instance::GetEconomicAI() const { return *m_pkEconomicAI; }
}
#include "GameCore/Player/EventManager.hpp"
inline void GameCore::Player::Instance::InitializeCivilization() {
}
namespace GameCore::Player {
inline GameCore::Player::EventManager & Instance::EditEvents() {
    return *m_pkEventManager;
}
}
namespace GameCore::Player {
inline bool Instance::GetDistrictAddNavalUnits(GameCore::DistrictTypes eDistrict) const {
    const auto &values = m_aDistrictAddNavalUnit.get();
    const int count = static_cast<int>(values.size());
    for (int i = 0; i < count; ++i) {
        if (values[i] != eDistrict) continue;
        return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline ::Types::Vector<GameCore::UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetFoundForeignContinentCityAddUnitClasses() const {
    return m_aFoundForeignContinentCityAddUnitClass.get();
}
}
namespace GameCore::Player {
inline ::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetDistrictAddNavalUnitsArray() const {
    return m_aDistrictAddNavalUnit.get();
}
}
namespace GameCore::Player {
inline ::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetAdditionalPillagingPlunderTypesImprovement(ImprovementTypes eImprovement) const {
    const auto& entries = m_aPillageAdditionals.get();
    const int count = static_cast<int>(entries.size());
    ::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0>> result;
    for (int i = 0; i < count; ++i) {
        if (entries.at(i).m_eImprovementType == eImprovement) {
            result.push_back(entries.at(i).m_ePlunderType);
        }
    }
    return result;
}
}
namespace GameCore::Player {
inline ::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetAdditionalPillagingPlunderTypesDistrict(DistrictTypes eDistrict) const {
    const auto& entries = m_aPillageAdditionals.get();
    const int count = static_cast<int>(entries.size());
    ::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0>> result;
    for (int i = 0; i < count; ++i) {
        if (entries.at(i).m_eDistrictType == eDistrict) {
            result.push_back(entries.at(i).m_ePlunderType);
        }
    }
    return result;
}
}

#pragma once
#include "GameCore/AI/CityPlanner.hpp"
#include "Types/Vector.inl"
#include "AutoVariable/ToString.inl"
#include "GameAttribute.inl"
#include "Types/VectorLifetime.inl"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/SiteEvaluators/EvalFunc.hpp"
#include "AutoVariableString.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "String/Basic.hpp"
inline int GameCore::AI::CityPlanner::GetExpansionScore() const {
    return m_expansionScore;
}
inline int GameCore::AI::CityPlanner::GetTurnsSinceLastCityFounding() const {
    return m_turnsSinceCityFounding;
}
namespace GameCore::AI {
inline GameCore::AI::BuildingPreference CityPlanner::GetDistrictPreference(GameCore::DistrictTypes district) const {
    if (m_districtPreferences[static_cast<unsigned long long>(district)] > 0)
        return BuildingPreference::FAVORED;
    return static_cast<BuildingPreference>(m_districtPreferences[static_cast<unsigned long long>(district)] >> 31);
}
}
namespace GameCore::AI {
inline GameCore::AI::BuildingPreference CityPlanner::GetWonderPreference(GameCore::BuildingTypes wonder) const {
    if (m_wonderPreferences[static_cast<unsigned long long>(wonder)] > 0)
        return BuildingPreference::FAVORED;
    return static_cast<BuildingPreference>(m_wonderPreferences[static_cast<unsigned long long>(wonder)] >> 31);
}
}
namespace GameCore::AI {
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityPlanner::EditDistrictPreferences() {
    return m_districtPreferences;
}
}
namespace GameCore::AI {
inline CityPlanner::CityPlanner()
    : m_player(nullptr) {}
}
namespace GameCore::AI {
inline CityPlanner::~CityPlanner() {
    Uninitialize();
}
}
namespace GameCore::AI {
inline void CityPlanner::Uninitialize() {
    m_settlePreferences.clear();
}
}
namespace GameCore::AI {
inline void CityPlanner::DoTurnActivate(int turnLimit, int settlementDecrement) {
    const int previous = m_turnsSinceCityFounding;
    m_turnsSinceCityFounding = int(unsigned(previous) + 1);
    if (previous >= turnLimit) {
        m_expansionScore = std::max(int(unsigned(m_expansionScore) - settlementDecrement), settlementDecrement);
        m_turnsSinceCityFounding = 0;
    }
}
}
namespace GameCore::AI {
inline void CityPlanner::SetBaseExpansionScore(int baseScore) {
    m_expansionScore = std::min(baseScore, m_expansionScore);
}
}
namespace GameCore::AI {
inline void CityPlanner::ResetExpansionScore(int baseScore, int perCity) {
    m_expansionScore = m_player->GetCities().GetCount() * perCity + baseScore;
    m_turnsSinceCityFounding = 0;
}
}
namespace GameCore::AI {
inline void CityPlanner::ChangeExpansionScore(int delta) {
    m_expansionScore = static_cast<int>(unsigned(m_expansionScore) + unsigned(delta));
}
}
inline GameCore::AI::CityPlanner::CityEvaluation & GameCore::AI::CityPlanner::GetSettlePreferences() { return m_settlePreferences; }
namespace GameCore::AI {
inline void CityPlanner::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& wondersHandler = Context::Globals::GetGame()->GetGlobalAi().GetWondersHandler();
    auto& districtsHandler = Context::Globals::GetGame()->GetGlobalAi().GetDistrictsHandler();
    auto& citySpecializationHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySpecializationHandler();
    auto& citySiteHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySiteHandler();
    wondersHandler.ExecuteAgendaQuery(m_wonderPreferences, agenda, m_player->GetHandicap());
    districtsHandler.ExecuteAgendaQuery(m_districtPreferences, agenda, m_player->GetHandicap());
    citySpecializationHandler.ExecuteAgendaQuery(m_defaultCitySpecializationOffsets, agenda, m_player->GetHandicap());
    citySiteHandler.ExecuteAgendaQuery(m_settlePreferences, agenda, m_player->GetHandicap());
}
}

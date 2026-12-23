#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/AI/CityPlanner.hpp"
#include "AutoVariableString.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"

// Linux XP2 RVA 0x2127bd0
int GameCore::AI::CityPlanner::GetExpansionScore() const {
    return m_expansionScore;
}

// Linux XP2 RVA 0x21d6600
int GameCore::AI::CityPlanner::GetTurnsSinceLastCityFounding() const {
    return m_turnsSinceCityFounding;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe2510
GameCore::AI::BuildingPreference CityPlanner::GetDistrictPreference(GameCore::DistrictTypes district) const {
    if (m_districtPreferences[static_cast<unsigned long>(district)] > 0)
        return BuildingPreference::FAVORED;
    return static_cast<BuildingPreference>(m_districtPreferences[static_cast<unsigned long>(district)] >> 31);
}

// Linux XP2 RVA 0x1fe5030
GameCore::AI::BuildingPreference CityPlanner::GetWonderPreference(GameCore::BuildingTypes wonder) const {
    if (m_wonderPreferences[static_cast<unsigned long>(wonder)] > 0)
        return BuildingPreference::FAVORED;
    return static_cast<BuildingPreference>(m_wonderPreferences[static_cast<unsigned long>(wonder)] >> 31);
}

// Linux XP2 RVA 0x21127e0
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityPlanner::EditDistrictPreferences() {
    return m_districtPreferences;
}

// Linux XP2 RVA 0x211ee60
CityPlanner::CityPlanner()
    : m_player(nullptr) {}

// Linux XP2 RVA 0x211eee0
CityPlanner::~CityPlanner() {
    Uninitialize();
}

// Linux XP2 RVA 0x211ef20
void CityPlanner::Uninitialize() {
    m_settlePreferences.clear();
}

// Linux XP2 RVA 0x211f030
void CityPlanner::DoTurnActivate(int turnLimit, int settlementDecrement) {
    const int previous = m_turnsSinceCityFounding;
    m_turnsSinceCityFounding = int(unsigned(previous) + 1);
    if (previous >= turnLimit) {
        m_expansionScore = std::max(int(unsigned(m_expansionScore) - settlementDecrement), settlementDecrement);
        m_turnsSinceCityFounding = 0;
    }
}

// Linux XP2 RVA 0x211f060
void CityPlanner::InitializeCityPriorities(
    const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >& yieldAdvantages,
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >& yieldPreferences) const {
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > yieldPriorityList;
    yieldPriorityList.reserve(yieldAdvantages.size());
    for (const FixedPointT<8>& curAdvantage : yieldAdvantages) {
        int& priority = yieldPriorityList.emplace_back();
        priority = 0;
        for (const FixedPointT<8>& compareAdvantage : yieldAdvantages) {
            if (compareAdvantage > curAdvantage) ++priority;
        }
    }

    yieldPreferences.assign(yieldAdvantages.size(), FixedPointT<8>(0));
    for (uint i = 0; i < yieldAdvantages.size(); ++i) {
        if (yieldPriorityList[i] == 0) {
            yieldPreferences[i] = -0.1f;
            continue;
        }
        if (yieldPriorityList[i] == yieldPriorityList.size() - 1)
            yieldPreferences[i] = 0.1f;
    }
}

// Linux XP2 RVA 0x2127bc0
void CityPlanner::SetBaseExpansionScore(int baseScore) {
    m_expansionScore = std::min(baseScore, m_expansionScore);
}

// Linux XP2 RVA 0x211fdf0
void CityPlanner::ResetExpansionScore(int baseScore, int perCity) {
    m_expansionScore = m_player->GetCities().GetCount() * perCity + baseScore;
    m_turnsSinceCityFounding = 0;
}

// Linux XP2 RVA 0x2127d70
void CityPlanner::ChangeExpansionScore(int delta) {
    m_expansionScore = static_cast<int>(unsigned(m_expansionScore) + unsigned(delta));
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21135a0
GameCore::AI::CityPlanner::CityEvaluation & GameCore::AI::CityPlanner::GetSettlePreferences() { return m_settlePreferences; }

namespace GameCore::AI {

// Linux XP2 RVA 0x211ef30
void CityPlanner::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& wondersHandler = Context::Globals::GetGame()->GetGlobalAi().GetWondersHandler();
    auto& districtsHandler = Context::Globals::GetGame()->GetGlobalAi().GetDistrictsHandler();
    auto& citySpecializationHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySpecializationHandler();
    auto& citySiteHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySiteHandler();
    wondersHandler.ExecuteAgendaQuery(m_wonderPreferences, agenda, m_player->GetHandicap());
    districtsHandler.ExecuteAgendaQuery(m_districtPreferences, agenda, m_player->GetHandicap());
    citySpecializationHandler.ExecuteAgendaQuery(m_defaultCitySpecializationOffsets, agenda, m_player->GetHandicap());
    citySiteHandler.ExecuteAgendaQuery(m_settlePreferences, agenda, m_player->GetHandicap());
}

} // namespace GameCore::AI

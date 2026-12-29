#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/EvalFunc.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
inline int GameCore::AI::CityPlanner::GetExpansionScore() const {
    return m_expansionScore;
}
inline int GameCore::AI::CityPlanner::GetTurnsSinceLastCityFounding() const {
    return m_turnsSinceCityFounding;
}
namespace GameCore::AI {
inline GameCore::AI::BuildingPreference CityPlanner::GetDistrictPreference(GameCore::DistrictTypes district) const {
    if (m_districtPreferences[static_cast<std::uint64_t>(district)] > 0)
        return BuildingPreference::FAVORED;
    return static_cast<BuildingPreference>(m_districtPreferences[static_cast<std::uint64_t>(district)] >> 31);
}
}
namespace GameCore::AI {
inline GameCore::AI::BuildingPreference CityPlanner::GetWonderPreference(GameCore::BuildingTypes wonder) const {
    if (m_wonderPreferences[static_cast<std::uint64_t>(wonder)] > 0)
        return BuildingPreference::FAVORED;
    return static_cast<BuildingPreference>(m_wonderPreferences[static_cast<std::uint64_t>(wonder)] >> 31);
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

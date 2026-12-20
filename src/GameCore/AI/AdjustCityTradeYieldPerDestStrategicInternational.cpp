#include "GameCore/AI/AdjustCityTradeYieldPerDestStrategicInternational.hpp"

#include "GameCore/AI/TradeAnalysis.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Utilities.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d83d0
GameEffectAnalysis::AnalysisData* AdjustCityTradeYieldPerDestStrategicInternational::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &CityTradeYieldChangeData::m_Amount,
                                                 &CityTradeYieldChangeData::m_YieldType);
}

// Linux XP2 RVA 0x20d8500
bool AdjustCityTradeYieldPerDestStrategicInternational::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityTradeYieldChangeData*>(baseData);
    if (!data) return false;
    if (!analysis.City || (analysis.Yield != YieldTypes{-1} && analysis.Yield != data->m_YieldType)) return true;
    const auto* routes = Simulation::TradeAnalysis::Routes(analysis);
    if (!routes) return false;
    const auto trade = analysis.City->GetTrade();
    // Linux XP2 RVA 0x20dce50
    const auto visit = [&](const GameCore::Trade::Route& route) {
        Simulation::TradeAnalysis::AddResourceYield(analysis, *routes, route,
            Utilities::MakeHash("RESOURCECLASS_STRATEGIC"), data->m_YieldType, data->m_Amount);
    };
    trade.IterateOutgoingRoutes(routes, visit);
    return true;
}

// Linux XP2 RVA 0x20e0610
AdjustCityTradeYieldPerDestStrategicInternational::CityTradeYieldChangeData::CityTradeYieldChangeData() = default;

// Linux XP2 RVA 0x20e2830
AdjustCityTradeYieldPerDestStrategicInternational::CityTradeYieldChangeData::~CityTradeYieldChangeData() = default;

} // namespace GameCore::AI

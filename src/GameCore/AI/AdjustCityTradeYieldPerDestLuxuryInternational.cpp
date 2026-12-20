#include "GameCore/AI/AdjustCityTradeYieldPerDestLuxuryInternational.hpp"

#include "GameCore/AI/TradeAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Utilities.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d81d0
GameEffectAnalysis::AnalysisData* AdjustCityTradeYieldPerDestLuxuryInternational::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &CityTradeYieldChangeData::m_Amount,
                                                 &CityTradeYieldChangeData::m_YieldType);
}

// Linux XP2 RVA 0x20d8300
bool AdjustCityTradeYieldPerDestLuxuryInternational::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityTradeYieldChangeData*>(baseData);
    if (!data) return false;
    if (!analysis.City || (analysis.Yield != YieldTypes{-1} && analysis.Yield != data->m_YieldType)) return true;
    const auto* routes = Simulation::TradeAnalysis::Routes(analysis);
    if (!routes) return false;
    const auto trade = analysis.City->GetTrade();
    // Linux XP2 RVA 0x20dcca0
    const auto visit = [&](const GameCore::Trade::Route& route) {
        Simulation::TradeAnalysis::AddResourceYield(analysis, *routes, route,
            Utilities::MakeHash("RESOURCECLASS_LUXURY"), data->m_YieldType, data->m_Amount);
    };
    trade.IterateOutgoingRoutes(routes, visit);
    return true;
}

// Linux XP2 RVA 0x20e0340
AdjustCityTradeYieldPerDestLuxuryInternational::CityTradeYieldChangeData::CityTradeYieldChangeData() = default;

// Linux XP2 RVA 0x20e2370
AdjustCityTradeYieldPerDestLuxuryInternational::CityTradeYieldChangeData::~CityTradeYieldChangeData() = default;

} // namespace GameCore::AI

namespace Simulation::TradeAnalysis {

void AddResourceYield(GameCore::AI::GameModifierAnalysis& analysis, const GameCore::Trade::Manager& routes,
                      const GameCore::Trade::Route& route, unsigned resourceClass, GameCore::YieldTypes yield, int amount) {
    const auto* destination = routes.FindCityTrade(route.GetDestinationCity());
    if (!destination) throw std::logic_error("missing trade route destination");
    const auto* resources = destination->m_pCity.IsNULL() ? destination->resources : &destination->GetCity().GetResources();
    if (!resources || !resources->area) throw std::logic_error("missing destination resource area");
    const int count = resources->CountLocalResources(resourceClass);
    const GameCore::FixedPoint change{int(unsigned(count) * unsigned(amount))};
    const auto income = GameCore::AI::ValueManager::NormalizeYields(change, yield, analysis.Player);
    const auto value = GameCore::AI::ValueManager::DiscountTimedIncomeStream(
        income, GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    YieldAnalysis::Accumulate(analysis, value.AsInt());
}

} // namespace Simulation::TradeAnalysis

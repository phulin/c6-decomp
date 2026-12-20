#include "GameCore/AI/AdjustCityTourismImprovementsEffect.hpp"

#include "GameCore/City/Culture.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/CityEffectAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace Simulation::AICities {

void AddTourism(GameCore::AI::GameModifierAnalysis& analysis, GameCore::FixedPoint amount) {
    using namespace GameCore;
    using AI::ValueManager;
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_TOURISM")};
    const auto income = ValueManager::NormalizePseudoYields(amount, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    YieldAnalysis::Accumulate(analysis, value.AsInt());
}

} // namespace Simulation::AICities

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2bc0
GameEffectAnalysis::AnalysisData* AdjustCityTourismImprovementsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &CityTourismImprovementData::m_amount);
}

// Linux XP2 RVA 0x20c2cb0
bool AdjustCityTourismImprovementsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityTourismImprovementData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;
    const auto& rates = analysis.City->yields;
    const auto* source = rates ? rates->great_work_source : nullptr;
    if (!source) return false;
    const unsigned current = source->GetTourismFromImprovements();
    Simulation::AICities::AddTourism(analysis, FixedPoint{int(current + unsigned(data->m_amount))});
    return true;
}

// Linux XP2 RVA 0x20de130
AdjustCityTourismImprovementsEffect::CityTourismImprovementData::CityTourismImprovementData() = default;

// Linux XP2 RVA 0x20e11d0
AdjustCityTourismImprovementsEffect::CityTourismImprovementData::~CityTourismImprovementData() = default;

} // namespace GameCore::AI

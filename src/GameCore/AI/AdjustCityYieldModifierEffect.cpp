#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/AI/AdjustCityYieldModifierEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c34d0
GameEffectAnalysis::AnalysisData* AdjustCityYieldModifierEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &YieldModifierData::m_multiplier);
}

// Linux XP2 RVA 0x20c3600
bool AdjustCityYieldModifierEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (!analysis.City || (analysis.Yield != YieldTypes{-1} && analysis.Yield != data->m_yield)) return false;
    const auto& city = *analysis.City;
    const auto* rates = city.yields ? &*city.yields : city.m_pCityBuildAI ? city.m_pCityBuildAI->yields : nullptr;
    if (!rates) return false;
    const int current = FixedPoint::FromRaw(rates->GetYield(int(data->m_yield))).AsInt();
    const int product = int(unsigned(std::min(current, 100)) * unsigned(data->m_multiplier));
    const auto income = ValueManager::NormalizeYields(FixedPoint{float(product) * 0.01f},
                                                      data->m_yield, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                              analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20de1c0
AdjustCityYieldModifierEffect::YieldModifierData::YieldModifierData() = default;

// Linux XP2 RVA 0x20e1250
AdjustCityYieldModifierEffect::YieldModifierData::~YieldModifierData() = default;

} // namespace GameCore::AI

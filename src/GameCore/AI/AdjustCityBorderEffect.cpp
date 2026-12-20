#include "GameCore/AI/AdjustCityBorderEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0410
GameEffectAnalysis::AnalysisData* AdjustCityBorderEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<CultureYieldData>();
    data->m_percentIncrease = FixedPoint{float(amount) * 0.01f};
    return data.release();
}

// Linux XP2 RVA 0x20c0550
bool AdjustCityBorderEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    if (!analysis.City) return true;
    const auto& city = *analysis.City;
    const auto* rates = city.yields ? &*city.yields : city.m_pCityBuildAI ? city.m_pCityBuildAI->yields : nullptr;
    const auto culture = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_CULTURE"));
    if (!rates || culture == YieldTypes{-1}) return false;
    const auto amount = FixedPoint::FromRaw(rates->GetYield(int(culture))) *
                        static_cast<const CultureYieldData*>(baseData)->m_percentIncrease;
    const auto income = ValueManager::NormalizeYields(amount, culture, analysis.Player);
    Simulation::YieldAnalysis::AddIncome(analysis, income * FixedPoint{0.5f});
    return true;
}

// Linux XP2 RVA 0x20ddbf0
AdjustCityBorderEffect::CultureYieldData::CultureYieldData() = default;

// Linux XP2 RVA 0x20e0ed0
AdjustCityBorderEffect::CultureYieldData::~CultureYieldData() = default;

} // namespace GameCore::AI

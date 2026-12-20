#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustCitySpyYieldEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d9470
GameEffectAnalysis::AnalysisData* AdjustCitySpyYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Percent", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<SpyYieldData>();
    data->m_percentage = FixedPoint{float(amount) * 0.01f};
    data->m_yield = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
    return data.release();
}

// Linux XP2 RVA 0x20d95e0
bool AdjustCitySpyYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto& data = *static_cast<const SpyYieldData*>(baseData);
    const auto value = ValueManager::NormalizeYields(data.m_percentage * FixedPoint{100}, data.m_yield, analysis.Player);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0750
AdjustCitySpyYieldEffect::SpyYieldData::SpyYieldData() = default;

// Linux XP2 RVA 0x20e2910
AdjustCitySpyYieldEffect::SpyYieldData::~SpyYieldData() = default;

} // namespace GameCore::AI

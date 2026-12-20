#include "GameCore/AI/AdjustCityTourismInEraEffect.hpp"

#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/CityEffectAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2dc0
GameEffectAnalysis::AnalysisData* AdjustCityTourismInEraEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int modifier = FixedPoint::FromRaw(processor.GetNumericValue("Modifier", 0)).AsInt();
    if (!modifier) return nullptr;
    auto data = std::make_unique<CityTourismData>();
    data->m_multiplier = modifier;
    data->m_era = static_cast<EraTypes>(
        processor.GetDefinitionIndex("MinimumEra", Definitions::GetEraDefinitions(), UINT32_MAX));
    return data.release();
}

// Linux XP2 RVA 0x20c2ef0
bool AdjustCityTourismInEraEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityTourismData*>(baseData);
    if (!data) return false;
    if (!analysis.City || (!analysis.Player && data->m_era != EraTypes{-1})) return true;
    const auto& rates = analysis.City->yields;
    const auto* source = rates ? rates->great_work_source : nullptr;
    if (!source) return false;
    const unsigned religious = source->GetReligiousTourism();
    const int total = int(religious + unsigned(source->GetNonreligiousTourism()));
    FixedPoint amount{float(total) * (float(data->m_multiplier) * 0.01f)};
    if (data->m_era != EraTypes{-1}) {
        const int difference = int(data->m_era) - analysis.Player->GetEra();
        amount *= FixedPoint{std::max(1.0f, 1.0f - float(difference) * 0.1f)};
    }
    Simulation::AICities::AddTourism(analysis, amount);
    return true;
}

// Linux XP2 RVA 0x20de160
AdjustCityTourismInEraEffect::CityTourismData::CityTourismData() = default;

// Linux XP2 RVA 0x20e11f0
AdjustCityTourismInEraEffect::CityTourismData::~CityTourismData() = default;

} // namespace GameCore::AI

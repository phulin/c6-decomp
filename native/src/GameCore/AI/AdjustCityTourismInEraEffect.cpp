#include "GameCore/AI/AdjustCityTourismInEraEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2dc0
GameEffectAnalysis::AnalysisData* AdjustCityTourismInEraEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int modifier = processor.GetNumericValue("Modifier", 0).AsInt();
    if (!modifier) return nullptr;
    auto data = std::make_unique<CityTourismData>();
    data->m_multiplier = modifier;
    data->m_era = static_cast<EraTypes>(
        processor.GetDefinitionIndex("MinimumEra", Definitions::GetEraDefinitions(), UINT32_MAX));
    return data.release();
}

} // namespace GameCore::AI

#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityTourismEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatWorkObjectType.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c28a0
GameEffectAnalysis::AnalysisData* AdjustCityTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("ScalingFactor", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1866, 0x33, 0) CityTourismData;
    data->m_multiplier = float(amount) * 0.01f;
    data->m_improvement = static_cast<ImprovementTypes>(
        processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX));
    data->m_greatWorkType = static_cast<GreatWorkObjectTypes>(
        processor.GetDefinitionIndex("GreatWorkObjectType", Definitions::GetGreatWorkObjectTypeDefinitions(), UINT32_MAX));
    data->m_effectsWonders = processor.GetBooleanValue("BoostsWonders", false);
    return data;
}

} // namespace GameCore::AI

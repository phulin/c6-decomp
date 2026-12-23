#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityUnitProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf380
GameEffectAnalysis::AnalysisData* AdjustCityUnitProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto& eras = Definitions::GetEraDefinitions();
    const auto start = processor.GetDefinitionIndex("StartEra", eras, UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEra", eras, UINT32_MAX);
    const float multiplier = float(amount) * 0.01f;
    if (!multiplier) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        891, 0x33, 0) CityUnitsData;
    data->m_amount = multiplier;
    data->m_startEra = EraTypes(int(start));
    data->m_endEra = EraTypes(int(end));
    return data;
}

} // namespace GameCore::AI

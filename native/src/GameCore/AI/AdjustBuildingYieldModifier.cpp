#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustBuildingYieldModifier.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bea50
GameEffectAnalysis::AnalysisData* AdjustBuildingYieldModifier::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (building == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        736, 0x33, 0) BuildingYieldData;
    data->m_amount = amount / 100;
    data->m_building = BuildingTypes(int(building));
    data->m_yield = YieldTypes(int(yield));
    return data;
}

} // namespace GameCore::AI

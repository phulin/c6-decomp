#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDiplomaticBuildingFavorPerTurnEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c71b0
GameEffectAnalysis::AnalysisData* AdjustDiplomaticBuildingFavorPerTurnEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (building == UINT32_MAX || !amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3207, 0x33, 0) BuildingFavorPerTurnData;
    data->m_amount = amount;
    data->m_building = BuildingTypes{int(building)};
    return data;
}

} // namespace GameCore::AI

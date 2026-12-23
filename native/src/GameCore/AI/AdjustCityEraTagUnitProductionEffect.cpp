#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityEraTagUnitProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/UnitPromotionClass.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20db4e0
GameEffectAnalysis::AnalysisData* AdjustCityEraTagUnitProductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto promotion = processor.GetDefinitionIndex("UnitPromotionClass",
        Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX);
    const auto era = processor.GetDefinitionIndex("EraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (era == UINT32_MAX || !amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8631, 0x33, 0) EraTagData;
    data->m_Amount = amount;
    data->m_ClassTag = UnitPromotionClassTypes(promotion);
    data->m_EraType = EraTypes(era);
    return data;
}

} // namespace GameCore::AI

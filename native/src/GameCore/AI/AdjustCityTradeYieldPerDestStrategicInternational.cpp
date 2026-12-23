#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityTradeYieldPerDestStrategicInternational.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d83d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityTradeYieldPerDestStrategicInternational::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityTradeYieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7757, 0x33, 0) CityTradeYieldChangeData;
    data->m_Amount = amount;
    data->m_YieldType = static_cast<YieldTypes>(yield);
    return data;
}

} // namespace GameCore::AI

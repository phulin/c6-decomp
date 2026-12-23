#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustTradeRouteDestinationAllyEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d9920
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteDestinationAllyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8148, 0x33, 0) TradeData;
    data->m_amount = amount;
    data->m_Yield = static_cast<YieldTypes>(yield);
    return data;
}

} // namespace GameCore::AI

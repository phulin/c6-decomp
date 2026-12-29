#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustTradeRouteCapacityEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc580
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteCapacityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3241, 0x33, 0) TradeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cc670
bool AdjustTradeRouteCapacityEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto value = ValueManager::TradeRouteValue(analysis.Player, FixedPoint{analysis.DiscountRate},
                                                      analysis.StartTurn, analysis.TimeHorizon, data->m_amount);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

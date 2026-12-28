#include <algorithm>

#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustFaithDispersalEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustFaithDispersalEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FAITH;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7ca0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustFaithDispersalEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FaithDispersalData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3364, 0x33, 0) FaithDispersalData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c7d90
bool AdjustFaithDispersalEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const FaithDispersalData*>(baseData);
    if (!analysis.Player) return true;

    FixedPoint xNumCamps{
        static_cast<int>(analysis.Player->GetTargets().GetKnowledgeBase().NumKnownCamps())};
    FixedPoint xScore = std::min(xNumCamps, FixedPoint{5}) * FixedPoint{data->m_amount};
    FixedPoint value = ValueManager::NormalizeYields(xScore, YIELD_FAITH, analysis.Player);
    const auto discounted = ValueManager::DiscountFixedAmount(
        value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

} // namespace GameCore::AI

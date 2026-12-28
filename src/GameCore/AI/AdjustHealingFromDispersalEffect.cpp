#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustHealingFromDispersalEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustHealingFromDispersalEffect.cpp.h"
#include <algorithm>

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9710
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustHealingFromDispersalEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    DispersalHealingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            2414, 0x33, 0) DispersalHealingData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c9800
bool AdjustHealingFromDispersalEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const DispersalHealingData*>(baseData);
    if (analysis.Player) {
        const FixedPoint xHealingScore =
            (FixedPoint{data->m_amount} / FixedPoint{10}).Ceil();
        const FixedPoint xNumCamps{
            int(analysis.Player->GetTargets().GetKnowledgeBase().NumKnownCamps())};
        const FixedPoint xScore = std::min(xNumCamps, FixedPoint{5}) * xHealingScore;
        const FixedPoint value = ValueManager::NormalizePseudoYields(
            xScore, GameCore::PSEUDOYIELD_UNIT_COMBAT, analysis.Player,
            static_cast<PlayerTypes>(-1));
        const FixedPoint discounted = ValueManager::DiscountFixedAmount(
            value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += discounted.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

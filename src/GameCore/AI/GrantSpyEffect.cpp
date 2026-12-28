#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantSpyEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantSpyEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6280
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantSpyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    SpyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7212, 0x33, 0) SpyData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d6370
bool GrantSpyEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const SpyData*>(baseData);
    if (analysis.Player) {
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                FixedPoint{data->m_amount}, PSEUDOYIELD_UNIT_SPY,
                analysis.Player, static_cast<PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

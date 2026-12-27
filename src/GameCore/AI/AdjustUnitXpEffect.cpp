#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitXpEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitXpEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ccd60
GameEffectAnalysis::AnalysisData* AdjustUnitXpEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    XpData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4646, 0x33, 0) XpData;
    data->m_amount = ValueManager::NormalizeYields(FixedPoint{float(amount) * 0.01f}, YIELD_GOLD, nullptr);
    return data;
}

// Linux XP2 RVA 0x20ccec0
bool AdjustUnitXpEffect::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;

    const XpData* const data = static_cast<const XpData*>(baseData);
    if (analysis.Unit) {
        if (analysis.Unit->IsCombat()) {
            analysis.ExpectedBonusValue += ValueManager::DiscountIncomeStream(
                data->m_amount * FixedPoint{analysis.Unit->GetExperience().GetLevel()},
                FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon).AsInt();
        }
        return true;
    }

    if (!analysis.City) return true;

    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        data->m_amount * analysis.City->GetYield(YIELD_PRODUCTION),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
        analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI

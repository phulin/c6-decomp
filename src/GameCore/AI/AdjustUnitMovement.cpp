#include <algorithm>

#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitMovement.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitMovement.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce3b0
GameEffectAnalysis::AnalysisData* AdjustUnitMovement::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6313, 0x33, 0) MoveData;
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20ce490
bool AdjustUnitMovement::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* const data = static_cast<const MoveData*>(baseData);
    if (analysis.Unit && !analysis.Unit->IsDelayedDeath() && analysis.Unit->IsCombat() &&
        analysis.Unit->GetPlot()) {
        FixedPoint cost = data->m_amount * 0.33f * analysis.Player->GetUnits().GetCost(analysis.Unit->GetType());
        analysis.ExpectedBonusValue = std::max(analysis.ExpectedBonusValue,
            ValueManager::NormalizePseudoYields(
                cost, GameCore::PSEUDOYIELD_UNIT_COMBAT, nullptr, static_cast<PlayerTypes>(-1)).AsInt());
    } else if (analysis.City) {
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                analysis.City->GetYield(GameCore::YIELD_PRODUCTION) * FixedPoint{data->m_amount},
                GameCore::PSEUDOYIELD_UNIT_COMBAT, nullptr, static_cast<PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

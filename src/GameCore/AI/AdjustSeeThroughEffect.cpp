#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustSeeThroughEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/AdjustSeeThroughEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce8f0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustSeeThroughEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5084, 0x33, 0) AnalysisData;
}

// Linux XP2 RVA 0x20ce930
bool AdjustSeeThroughEffect::Analyze(
    GameModifierAnalysis & analysis, const GameEffectAnalysis::AnalysisData *, AiMapChanges &) const {
    if (analysis.Unit) {
        const FixedPoint cost{
            float(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) * 0.25f};
        analysis.ExpectedBonusValue += ValueManager::NormalizeYields(
            cost, YIELD_PRODUCTION, nullptr).AsInt();

        if (analysis.Player && analysis.Player->GetTargets().GetAreaPercentRevealed(
                analysis.Unit->GetPlot()->GetArea()->GetID()) > 0.75f) {
            analysis.ExpectedBonusValue <<= 1;
        }
    }
    return true;
}

} // namespace GameCore::AI

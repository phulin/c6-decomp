#include "GameCore/AI/GameEffectAnalysis.inl"
#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitTerrainEffect.hpp"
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
#include "au/GameCore/AI/AdjustUnitTerrainEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce260
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitTerrainEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    // Linux XP2 RVA 0x20df110
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4992, 0x33, 0) GameEffectAnalysis::AnalysisData;
}

// Linux XP2 RVA 0x20ce2a0
bool AdjustUnitTerrainEffect::Analyze(
    GameModifierAnalysis & analysis, const GameEffectAnalysis::AnalysisData *, AiMapChanges &) const {
    if (analysis.Unit && !analysis.Unit->IsDelayedDeath() && analysis.Unit->GetPlot()) {
        const FixedPoint cost{
            float(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) * 0.33f};
        analysis.ExpectedBonusValue += ValueManager::NormalizeYields(
            cost, YIELD_PRODUCTION, nullptr).AsInt();

        if (analysis.Player && analysis.Player->GetTargets().GetAreaPercentRevealed(
                analysis.Unit->GetPlot()->GetArea()->GetID()) <= 0.25f) {
            analysis.ExpectedBonusValue <<= 1;
        }
    }
    return true;
}

} // namespace GameCore::AI

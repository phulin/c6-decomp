#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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

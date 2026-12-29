#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

#include <cassert>
#include <memory>

using namespace GameCore::AI;

int main() {
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    AlwaysMetRequirement always;
    NeverMetRequirement never;
    assert(always.MeetsRequirement(analysis, nullptr, changes));
    assert(!never.MeetsRequirement(analysis, nullptr, changes));
    GameRequirementAnalysis::AnalysisData source;
    assert(!always.clone(&source));

    AdjustUnitPropertyEffect property;
    assert(!property.InitializeData({{"Amount", "1"}}));
    assert(!property.InitializeData({{"Amount", "0.5"}, {"Key", "Test"}}));
    std::unique_ptr<GameEffectAnalysis::AnalysisData> data(
        property.InitializeData({{"Amount", "-0.5"}, {"Key", "Test"}}));
    assert(data);
    analysis.ExpectedBonusValue = 17;
    assert(!property.Analyze(analysis, nullptr, changes));
    assert(property.Analyze(analysis, data.get(), changes));
    AdjustUnitAttackWallEffect wall;
    data.reset(wall.InitializeData({{"Enable", "false"}}));
    assert(data && wall.Analyze(analysis, data.get(), changes));
    assert(!wall.Analyze(analysis, nullptr, changes));
    assert(analysis.ExpectedBonusValue == 17);
}

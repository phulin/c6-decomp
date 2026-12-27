#include "GameCore/AI/PlotIsCoastRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "au/GameCore/AI/PlotIsCoastRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1170
GameRequirementAnalysis::DataPtr PlotIsCoastRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f1180
bool PlotIsCoastRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Plot && analysis.Plot->IsShallowWater();
}

} // namespace GameCore::AI

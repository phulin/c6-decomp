#include "GameCore/AI/PlotAdjacentToRiverRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee5f0
GameRequirementAnalysis::DataPtr PlotAdjacentToRiverRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

} // namespace GameCore::AI

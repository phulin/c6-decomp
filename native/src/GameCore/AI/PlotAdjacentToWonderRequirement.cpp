#include "GameCore/AI/PlotAdjacentToWonderRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee1f0
GameRequirementAnalysis::DataPtr PlotAdjacentToWonderRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

} // namespace GameCore::AI

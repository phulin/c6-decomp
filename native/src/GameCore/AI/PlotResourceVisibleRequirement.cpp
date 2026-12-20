#include "GameCore/AI/PlotResourceVisibleRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1b10
GameRequirementAnalysis::DataPtr PlotResourceVisibleRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

} // namespace GameCore::AI

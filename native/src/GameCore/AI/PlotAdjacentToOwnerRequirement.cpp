#include "GameCore/AI/PlotAdjacentToOwnerRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee0b0
GameRequirementAnalysis::DataPtr PlotAdjacentToOwnerRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

} // namespace GameCore::AI

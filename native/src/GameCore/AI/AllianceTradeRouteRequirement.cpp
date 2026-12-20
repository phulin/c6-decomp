#include "GameCore/AI/AllianceTradeRouteRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1d10
GameRequirementAnalysis::DataPtr AllianceTradeRouteRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

} // namespace GameCore::AI

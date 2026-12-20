#include "GameCore/AI/CityIsOwnerCapitalContinentRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef070
GameRequirementAnalysis::DataPtr CityIsOwnerCapitalContinentRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

} // namespace GameCore::AI

#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f3800
GameRequirementAnalysis::DataPtr GameRequirementAnalysis::clone(DataPtr) const {
    return nullptr;
}

} // namespace GameCore::AI

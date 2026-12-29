#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "au/GameCore/AI/GameRequirementAnalysis.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f3800
GameRequirementAnalysis::DataPtr GameRequirementAnalysis::clone(DataPtr) const {
    return nullptr;
}

} // namespace GameCore::AI

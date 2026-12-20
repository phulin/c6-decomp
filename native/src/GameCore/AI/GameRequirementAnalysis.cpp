#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f3800
GameRequirementAnalysis::DataPtr GameRequirementAnalysis::clone(DataPtr) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f38b0
GameRequirementAnalysis::AnalysisData::AnalysisData() = default;

// Linux XP2 RVA 0x20f38e0
// Linux XP2 RVA 0x20f39b0
GameRequirementAnalysis::AnalysisData::~AnalysisData() = default;

} // namespace GameCore::AI

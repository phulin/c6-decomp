#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotAdjacentToImprovementRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee060
GameRequirementAnalysis::DataPtr PlotAdjacentToImprovementRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        321, 0x33, 0) AdjacentImprovementData;
    copy->m_improvement = static_cast<const AdjacentImprovementData*>(data)->m_improvement;
    return copy;
}

} // namespace GameCore::AI

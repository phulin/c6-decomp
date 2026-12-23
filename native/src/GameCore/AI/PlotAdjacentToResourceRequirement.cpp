#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotAdjacentToResourceRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee560
GameRequirementAnalysis::DataPtr PlotAdjacentToResourceRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        429, 0x33, 0) AdjacentResourceData;
    copy->m_resourceClass = static_cast<const AdjacentResourceData*>(data)->m_resourceClass;
    return copy;
}

} // namespace GameCore::AI

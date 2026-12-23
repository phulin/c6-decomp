#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotImprovedResourceClassRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1620
GameRequirementAnalysis::DataPtr PlotImprovedResourceClassRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1561, 0x33, 0) ResourceClassData;
    copy->m_resourceClass = static_cast<const ResourceClassData*>(data)->m_resourceClass;
    return copy;
}

} // namespace GameCore::AI

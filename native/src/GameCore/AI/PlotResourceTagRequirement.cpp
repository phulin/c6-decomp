#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotResourceTagRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1850
GameRequirementAnalysis::DataPtr PlotResourceTagRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1592, 0x33, 0) ResourceTagData;
    copy->m_tag = static_cast<const ResourceTagData*>(data)->m_tag;
    return copy;
}

} // namespace GameCore::AI

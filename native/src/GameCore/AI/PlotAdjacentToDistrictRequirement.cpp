#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotAdjacentToDistrictRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ed9d0
GameRequirementAnalysis::DataPtr PlotAdjacentToDistrictRequirement::clone(DataPtr data) const {
    // Linux XP2 RVA 0x20f38b0
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        169, 0x33, 0) AdjacentDistrictData;
    copy->m_district = static_cast<const AdjacentDistrictData*>(data)->m_district;
    return copy;
}

} // namespace GameCore::AI

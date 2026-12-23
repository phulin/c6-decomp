#include "Platform/Memory.hpp"
#include "GameCore/AI/DistrictMatchesRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/District/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef500
GameRequirementAnalysis::DataPtr DistrictMatchesRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        878, 0x33, 0) DistrictTypeData;
    copy->m_district = static_cast<const DistrictTypeData*>(data)->m_district;
    return copy;
}

// Linux XP2 RVA 0x20ef4d0
bool DistrictMatchesRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data) return false;
    const auto district = analysis.DistrictInstance
        ? analysis.DistrictInstance->GetType() : analysis.District;
    return district != static_cast<DistrictTypes>(-1) && district == static_cast<const DistrictTypeData*>(data)->m_district;
}

} // namespace GameCore::AI

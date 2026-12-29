#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "au/GameCore/AI/DistrictMatchesRequirement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef380
GameRequirementAnalysis::DataPtr DistrictMatchesRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto districtIt = arguments.find("DistrictType");
    if (districtIt == arguments.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        843, 0x33, 0) DistrictTypeData;
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    const auto districtType = std::find_if(
        districtDefinitions.begin(), districtDefinitions.end(),
        // Linux XP2 RVA 0x20f2dc0
        [&districtIt](const Definition::District* const& district) {
            return districtIt->second == district->GetDistrictType();
        });
    if (districtType != districtDefinitions.end()) {
        data->m_district = static_cast<DistrictTypes>(static_cast<int>((*districtType)->GetCollectionIndex()));
    }
    return data;
}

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
    const auto* requirementData = static_cast<const DistrictTypeData*>(data);
    if (analysis.DistrictInstance) {
        return analysis.DistrictInstance->GetType() == requirementData->m_district;
    }
    const auto district = analysis.District;
    if (district != static_cast<DistrictTypes>(-1)) return district == requirementData->m_district;
    return false;
}

} // namespace GameCore::AI

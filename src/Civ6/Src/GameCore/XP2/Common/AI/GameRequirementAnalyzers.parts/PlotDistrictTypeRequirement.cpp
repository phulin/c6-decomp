#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "au/GameCore/AI/PlotDistrictTypeRequirement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0350
GameRequirementAnalysis::DataPtr PlotDistrictTypeRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto districtIt = arguments.find("DistrictType");
    if (districtIt == arguments.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1189, 0x33, 0) DistrictTypeData;
    const auto& districtDefinitions = GameCore::Definitions::GetDistrictDefinitions();
    const auto districtType = std::find_if(districtDefinitions.begin(), districtDefinitions.end(),
        // Linux XP2 RVA 0x20f2f00
        [&districtIt](const GameCore::Definition::District* const& district) {
            return districtIt->second == district->GetDistrictType();
        });
    if (districtType != districtDefinitions.end())
        data->m_district = static_cast<DistrictTypes>((*districtType)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20f0500
GameRequirementAnalysis::DataPtr PlotDistrictTypeRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1216, 0x33, 0) DistrictTypeData;
    copy->m_district = static_cast<const DistrictTypeData*>(data)->m_district;
    return copy;
}

// Linux XP2 RVA 0x20f04a0
bool PlotDistrictTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictTypeData*>(baseData);
    if (!analysis.Plot) return false;
    const auto district = analysis.Plot->GetCityAttributes().GetDistrictType();
    return data && district != static_cast<DistrictTypes>(-1) &&
           analysis.Plot->GetCityAttributes().GetDistrictType() == data->m_district;
}

} // namespace GameCore::AI

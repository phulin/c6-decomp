#include "GameCore/AI/GameRequirementAnalysis.inl"
#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotAdjacentToDistrictRequirement.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "au/GameCore/AI/PlotAdjacentToDistrictRequirement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ed790
GameRequirementAnalysis::DataPtr PlotAdjacentToDistrictRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto districtIt = arguments.find("DistrictType");
    if (districtIt == arguments.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        130, 0x33, 0) AdjacentDistrictData;
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    const auto districtType = std::find_if(
        districtDefinitions.begin(), districtDefinitions.end(),
        // Linux XP2 RVA 0x20f2470
        [&districtIt](const Definition::District* const& district) {
            return districtIt->second == district->GetDistrictType();
        });
    if (districtType != districtDefinitions.end()) {
        data->m_district = static_cast<DistrictTypes>(static_cast<int>((*districtType)->GetCollectionIndex()));
    }
    return data;
}

// Linux XP2 RVA 0x20ed8e0
bool PlotAdjacentToDistrictRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        const auto& map = Context::Globals::GetMap();
        DistrictTypes matchingDistrict =
            static_cast<const AdjacentDistrictData*>(data)->m_district;
        bool hasNeighborDistrict = false;
        // Linux XP2 RVA 0x20f25b0
        auto checkForDistrictFcn =
            [&hasNeighborDistrict, matchingDistrict, &changes](const Map::Plot::Instance* plot) {
                const auto change = std::find_if(changes.begin(), changes.end(),
                    // Linux XP2 RVA 0x20f2650
                    [plot](const AiMapChange& change) {
                        return change.PlotIndex == plot->GetIndex();
                    });
                if (change != changes.end() && change->AddedDistrict == matchingDistrict) {
                    hasNeighborDistrict = true;
                }
                if (plot->GetCityAttributes().GetDistrictType() == matchingDistrict) {
                    hasNeighborDistrict = true;
                }
            };
        map->IterateRing(analysis.Plot, 1, checkForDistrictFcn);
        if (hasNeighborDistrict) return true;
    }
    return false;
}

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

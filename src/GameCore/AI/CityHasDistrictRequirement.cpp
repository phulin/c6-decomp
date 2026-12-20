#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/AI/CityHasDistrictRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee820
GameRequirementAnalysis::DataPtr CityHasDistrictRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    auto data = std::make_unique<DistrictTypeData>();
    data->m_districtType = DistrictTypes(processor.GetDefinitionIndex(
        "DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX));
    return data.release();
}

// Linux XP2 RVA 0x20ee8f0
bool CityHasDistrictRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data || !analysis.City) return false;
    const auto type = static_cast<const DistrictTypeData*>(data)->m_districtType;
    if (type == DistrictTypes{-1}) return false;
    if (analysis.District == type) return true;
    if (const auto* districts = analysis.City->GetDistricts().production) {
        Simulation::PlotYield::CityState view{};
        for (const auto* district : districts->districts)
            view.districts.push_back(district ? &district->state : nullptr);
        if (view.HasDistrict(districts->Yields().defs, int(type), true, true)) return true;
    }
    const auto* definition = Definitions::GetDistrictDefinitions().At(unsigned(type));
    for (const auto* link : definition->GetReplacedByCollection()) {
        const auto* replacement = link->GetReplacementDistrictReference();
        if (analysis.District == DistrictTypes(replacement->GetCollectionIndex())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20ee9c0
GameRequirementAnalysis::DataPtr CityHasDistrictRequirement::clone(DataPtr data) const {
    auto* copy = new DistrictTypeData;
    copy->m_districtType = static_cast<const DistrictTypeData*>(data)->m_districtType;
    return copy;
}

// Linux XP2 RVA 0x20f3260
CityHasDistrictRequirement::DistrictTypeData::DistrictTypeData() = default;

// Linux XP2 RVA 0x20f39c0
CityHasDistrictRequirement::DistrictTypeData::~DistrictTypeData() = default;

} // namespace GameCore::AI

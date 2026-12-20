#include "Simulation/DistrictYields.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/AI/CityHasGoodDistrictRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eec00
GameRequirementAnalysis::DataPtr CityHasGoodDistrictRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (yield == UINT32_MAX || district == UINT32_MAX) return nullptr;
    auto* data = new DistrictData;
    data->m_amount = amount;
    data->m_district = DistrictTypes(district);
    data->m_yield = YieldTypes(yield);
    return data;
}

// Linux XP2 RVA 0x20eed80
bool CityHasGoodDistrictRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data || !analysis.City) return false;
    const auto* info = static_cast<const DistrictData*>(data);
    const auto* districts = analysis.City->GetDistricts().production;
    const auto* district = districts ? districts->GetDistrict(int(info->m_district), true) : nullptr;
    if (!district || !district->native || !district->yields ||
        district->yields->GetAdjacencyYield(int(info->m_yield), false) < info->m_amount) return false;
    analysis.DistrictInstance = district->native;
    return true;
}

// Linux XP2 RVA 0x20eedf0
GameRequirementAnalysis::DataPtr CityHasGoodDistrictRequirement::clone(DataPtr data) const {
    auto* copy = new DistrictData;
    const auto* info = static_cast<const DistrictData*>(data);
    copy->m_amount = info->m_amount;
    copy->m_district = info->m_district;
    copy->m_yield = info->m_yield;
    return copy;
}

// Linux XP2 RVA 0x20f32e0
CityHasGoodDistrictRequirement::DistrictData::DistrictData() = default;

// Linux XP2 RVA 0x20f3a00
CityHasGoodDistrictRequirement::DistrictData::~DistrictData() = default;

} // namespace GameCore::AI

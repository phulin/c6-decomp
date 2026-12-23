#include "GameCore/AI/CityHasDistrictRequirement.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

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

// Linux XP2 RVA 0x20ee9c0
GameRequirementAnalysis::DataPtr CityHasDistrictRequirement::clone(DataPtr data) const {
    auto* copy = new DistrictTypeData;
    copy->m_districtType = static_cast<const DistrictTypeData*>(data)->m_districtType;
    return copy;
}

} // namespace GameCore::AI

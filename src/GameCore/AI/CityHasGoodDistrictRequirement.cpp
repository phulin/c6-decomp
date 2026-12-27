#include "Platform/Memory.hpp"
#include "GameCore/AI/CityHasGoodDistrictRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/CityHasGoodDistrictRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eec00
GameRequirementAnalysis::DataPtr CityHasGoodDistrictRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    DistrictData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (yield == UINT32_MAX || district == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        617, 0x33, 0) DistrictData;
    data->m_amount = amount;
    data->m_district = DistrictTypes(district);
    data->m_yield = YieldTypes(yield);
    return data;
}

// Linux XP2 RVA 0x20eedf0
GameRequirementAnalysis::DataPtr CityHasGoodDistrictRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        642, 0x33, 0) DistrictData;
    const auto* info = static_cast<const DistrictData*>(data);
    copy->m_amount = info->m_amount;
    copy->m_district = info->m_district;
    copy->m_yield = info->m_yield;
    return copy;
}

// Linux XP2 RVA 0x20eed80
bool CityHasGoodDistrictRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (analysis.City != nullptr && baseData != nullptr) {
        const auto* const data = static_cast<const DistrictData*>(baseData);
        const auto* const district = analysis.City->GetDistricts().GetDistrict(data->m_district, true);
        if (district != nullptr && district->GetAdjacencyYield(data->m_yield, false) >= data->m_amount) {
            analysis.DistrictInstance = district;
            return true;
        }
    }
    return false;
}

} // namespace GameCore::AI

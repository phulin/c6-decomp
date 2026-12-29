#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/CityHasPopulationRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eee50
GameRequirementAnalysis::DataPtr CityHasPopulationRequirement::InitializeData(const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount <= 0) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        658, 0x33, 0) PopulationData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20eef80
GameRequirementAnalysis::DataPtr CityHasPopulationRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        679, 0x33, 0) PopulationData;
    copy->m_amount = static_cast<const PopulationData*>(data)->m_amount;
    return copy;
}

// Linux XP2 RVA 0x20eef50
bool CityHasPopulationRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (baseData && analysis.City) {
        const auto* const data = static_cast<const PopulationData*>(baseData);
        if (analysis.City->GetPopulation() >= data->m_amount) return true;
    }
    return false;
}

} // namespace GameCore::AI

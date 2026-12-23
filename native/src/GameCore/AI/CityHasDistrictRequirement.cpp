#include "Platform/Memory.hpp"
#include "GameCore/AI/CityHasDistrictRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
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
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        506, 0x33, 0) DistrictTypeData;
    data->m_districtType = DistrictTypes(processor.GetDefinitionIndex(
        "DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX));
    return data;
}

// Linux XP2 RVA 0x20ee9c0
GameRequirementAnalysis::DataPtr CityHasDistrictRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        539, 0x33, 0) DistrictTypeData;
    copy->m_districtType = static_cast<const DistrictTypeData*>(data)->m_districtType;
    return copy;
}

// Linux XP2 RVA 0x20ee8f0
bool CityHasDistrictRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    const auto* const classData = static_cast<const DistrictTypeData*>(data);
    if (classData && analysis.City) {
        if (classData->m_districtType != DistrictTypes::NO_DISTRICT) {
            if (analysis.District == classData->m_districtType) return true;
            if (analysis.City->GetDistricts().HasDistrict(classData->m_districtType, true, true)) return true;
            const auto* const district = Definitions::GetDistrictDefinitions()
                .At(static_cast<unsigned>(classData->m_districtType));
            const auto& replacements = district->GetReplacedByCollection();
            for (const auto* const& replaceDistrict : replacements) {
                if (analysis.District == static_cast<DistrictTypes>(
                        replaceDistrict->GetReplacementDistrictReference()->GetCollectionIndex())) return true;
            }
        }
    }
    return false;
}

} // namespace GameCore::AI

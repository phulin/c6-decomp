#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/CityHasDistrictRequirement.cpp.h"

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
    if (analysis.City != nullptr && data != nullptr) {
        const auto* const classData = static_cast<const DistrictTypeData*>(data);
        if (classData->m_districtType == DistrictTypes::NO_DISTRICT) return false;

        if (analysis.District == classData->m_districtType ||
            analysis.City->GetDistricts().HasDistrict(classData->m_districtType, true, true)) {
            return true;
        }

        for (const auto* const& replaceDistrict : Definitions::GetDistrictDefinitions()
                .At(static_cast<unsigned>(classData->m_districtType))->GetReplacedByCollection()) {
            if (analysis.District == static_cast<DistrictTypes>(
                    replaceDistrict->GetReplacementDistrictReference()->GetCollectionIndex())) return true;
        }
    }
    return false;
}

} // namespace GameCore::AI

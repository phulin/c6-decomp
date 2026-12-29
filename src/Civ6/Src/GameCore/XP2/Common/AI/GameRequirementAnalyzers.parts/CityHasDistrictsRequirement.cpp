#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameEffects/LexicalConversion/Functions.hpp"
#include "au/GameCore/AI/CityHasDistrictsRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eea10
GameRequirementAnalysis::DataPtr CityHasDistrictsRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    NumDistrictsData* data = nullptr;
    const auto numNeeded = arguments.find("Amount");
    if (numNeeded != arguments.end()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            551, 0x33, 0) NumDistrictsData;
        GameEffects::LexicalConversion::Convert(numNeeded->second, data->m_numDistricts);
    }
    return data;
}

// Linux XP2 RVA 0x20eeb30
GameRequirementAnalysis::DataPtr CityHasDistrictsRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        573, 0x33, 0) NumDistrictsData;
    copy->m_numDistricts = static_cast<const NumDistrictsData*>(data)->m_numDistricts;
    return copy;
}

// Linux XP2 RVA 0x20eeae0
bool CityHasDistrictsRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.City && data) {
        const auto* const classData = static_cast<const NumDistrictsData*>(data);
        if (analysis.City->GetDistricts().GetNumDistricts(true, true, false, true, false) >=
            classData->m_numDistricts) return true;
    }
    return false;
}

} // namespace GameCore::AI

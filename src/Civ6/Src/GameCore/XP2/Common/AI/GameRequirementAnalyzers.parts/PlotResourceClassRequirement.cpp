#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/AI/PlotResourceClassRequirement.cpp.h"

#include <cstring>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f11d0
GameRequirementAnalysis::DataPtr PlotResourceClassRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    ResourceClassData* data = nullptr;
    const auto resourceIt = arguments.find("ResourceClassType");
    if (resourceIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1508, 0x33, 0) ResourceClassData;
        data->m_resourceClass = resourceIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20f12e0
bool PlotResourceClassRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Plot != nullptr && analysis.Plot->GetResourceType() != ResourceTypes::NO_RESOURCE &&
        data != nullptr) {
        const auto& defs = Definitions::GetResourceDefinitions();
        String::Basic matchingResource = static_cast<const ResourceClassData*>(data)->m_resourceClass;
        return std::strcmp(matchingResource.c_str(),
            defs.At(unsigned(analysis.Plot->GetResourceType()))->GetResourceClassType()) == 0;
    }
    return false;
}

// Linux XP2 RVA 0x20f13a0
GameRequirementAnalysis::DataPtr PlotResourceClassRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1528, 0x33, 0) ResourceClassData;
    copy->m_resourceClass = static_cast<const ResourceClassData*>(data)->m_resourceClass;
    return copy;
}

} // namespace GameCore::AI

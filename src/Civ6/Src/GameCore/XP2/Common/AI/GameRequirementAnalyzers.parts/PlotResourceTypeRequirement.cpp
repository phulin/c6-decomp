#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "au/GameCore/AI/PlotResourceTypeRequirement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f18e0
GameRequirementAnalysis::DataPtr PlotResourceTypeRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto resourceIt = arguments.find("ResourceType");
    if (resourceIt == arguments.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1604, 0x33, 0) ResourceTypeData;

    const auto& resourceDefinitions = Definitions::GetResourceDefinitions();
    const auto& resourceType = std::find_if(
        resourceDefinitions.begin(), resourceDefinitions.end(),
        // Linux XP2 RVA 0x20f3070
        [resourceIt](const Definition::Resource* const& resource) {
            return resourceIt->second == resource->GetResourceType();
        });
    if (resourceType != resourceDefinitions.end()) {
        data->m_resource = static_cast<ResourceTypes>((*resourceType)->GetCollectionIndex());
    } else {
        data->m_resource = static_cast<ResourceTypes>(-1);
        if (auto* log = Context::Globals::GetLogging()->GetLogFile(0xfb86ecbfu)) {
            log->Message("PlotResourceTypeRequirement: Could not find definition for resource %s",
                         resourceIt->second.c_str());
        }
    }
    return data;
}

// Linux XP2 RVA 0x20f1ac0
GameRequirementAnalysis::DataPtr PlotResourceTypeRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1639, 0x33, 0) ResourceTypeData;
    copy->m_resource = static_cast<const ResourceTypeData*>(data)->m_resource;
    return copy;
}

// Linux XP2 RVA 0x20f1a70
bool PlotResourceTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ResourceTypeData*>(baseData);
    if (!analysis.Plot) return false;
    const auto resource = analysis.Plot->GetResourceType();
    if (data) return resource != static_cast<ResourceTypes>(-1) &&
           analysis.Plot->GetResourceType() == data->m_resource;
    return false;
}

} // namespace GameCore::AI

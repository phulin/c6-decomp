#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "au/GameCore/AI/PlotImprovedResourceClassRequirement.cpp.h"
#include <cstring>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1430
GameRequirementAnalysis::DataPtr PlotImprovedResourceClassRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    ResourceClassData* data = nullptr;
    const auto resourceIt = arguments.find("ResourceClassType");
    if (resourceIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1540, 0x33, 0) ResourceClassData;
        data->m_resourceClass = resourceIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20f1540
bool PlotImprovedResourceClassRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!analysis.Plot || !analysis.Player) return false;

    const GameCore::ResourceTypes visibleResource = analysis.Player->GetResources().GetVisibleResource(
        analysis.Plot->GetResourceType());
    if (visibleResource == static_cast<GameCore::ResourceTypes>(-1) || !baseData) return false;

    const auto& definitions = GameCore::Definitions::GetResourceDefinitions();
    const String::Basic matchingResource = static_cast<const ResourceClassData*>(baseData)->m_resourceClass;
    return std::strcmp(matchingResource.c_str(),
        definitions.At(static_cast<unsigned int>(analysis.Plot->GetResourceType()))->GetResourceClassType()) == 0;
}

// Linux XP2 RVA 0x20f1620
GameRequirementAnalysis::DataPtr PlotImprovedResourceClassRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1561, 0x33, 0) ResourceClassData;
    copy->m_resourceClass = static_cast<const ResourceClassData*>(data)->m_resourceClass;
    return copy;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "au/GameCore/AI/PlotResourceTagRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f16b0
GameRequirementAnalysis::DataPtr PlotResourceTagRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    ResourceTagData* data = nullptr;
    const auto tagIt = arguments.find("Tag");
    if (tagIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1573, 0x33, 0) ResourceTagData;
        data->m_tag = tagIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20f17c0
bool PlotResourceTagRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!analysis.Plot) return false;

    const auto resourceType = analysis.Plot->GetResourceType();
    if (!baseData || resourceType == static_cast<GameCore::ResourceTypes>(-1)) return false;

    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>& neededTag =
        static_cast<const ResourceTagData*>(baseData)->m_tag;
    const auto& resourceDefinitions = Definitions::GetResourceDefinitions();
    const auto* resource = resourceDefinitions.At(
        static_cast<unsigned int>(analysis.Plot->GetResourceType()));
    const unsigned int resourceTypeHash = resource->GetTypeHash();
    const auto* tags = Context::Globals::GetTags();
    return tags->HasTag(resourceTypeHash, neededTag.c_str());
}

// Linux XP2 RVA 0x20f1850
GameRequirementAnalysis::DataPtr PlotResourceTagRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1592, 0x33, 0) ResourceTagData;
    copy->m_tag = static_cast<const ResourceTagData*>(data)->m_tag;
    return copy;
}

} // namespace GameCore::AI

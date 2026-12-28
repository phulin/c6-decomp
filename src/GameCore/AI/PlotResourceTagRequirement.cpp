#include "Platform/Memory.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/PlotResourceTagRequirement.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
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

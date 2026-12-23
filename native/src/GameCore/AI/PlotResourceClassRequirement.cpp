#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotResourceClassRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

#include <cstring>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f11d0
GameRequirementAnalysis::DataPtr PlotResourceClassRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto resourceIt = arguments.find("ResourceClassType");
    if (resourceIt == arguments.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1508, 0x33, 0) ResourceClassData;
    data->m_resourceClass = resourceIt->second.c_str();
    return data;
}

// Linux XP2 RVA 0x20f12e0
bool PlotResourceClassRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!analysis.Plot) return false;

    const auto resource = analysis.Plot->GetResourceType();
    if (!data || resource == static_cast<GameCore::ResourceTypes>(-1)) return false;

    const auto& defs = Definitions::GetResourceDefinitions();
    const String::Basic matchingResource =
        static_cast<const ResourceClassData*>(data)->m_resourceClass;
    return std::strcmp(
        matchingResource.c_str(),
        defs.At(static_cast<unsigned int>(analysis.Plot->GetResourceType()))->GetResourceClassType()) == 0;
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

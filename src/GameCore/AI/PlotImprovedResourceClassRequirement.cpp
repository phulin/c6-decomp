#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotImprovedResourceClassRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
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

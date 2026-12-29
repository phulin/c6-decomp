#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotResourceTypeMatches.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentTerrainTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAnyAdjacentResource.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotNearCapital.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotWonderEra.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlotResourceTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238f8b0
bool PlotResourceTypeMatches::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    std::array<unsigned int, 32> resourceIndices;
    const auto resourceIndicesEnd = arguments.GetDefinitionIndices(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), resourceIndices);

    m_Resources.clear();
    m_Resources.reserve(32);
    for (auto index = resourceIndices.begin(); index != resourceIndicesEnd; ++index)
        m_Resources.push_back(GameCore::ResourceTypes(*index));

    std::weak_ptr<PlotResourceTypeMatches> weak =
        std::static_pointer_cast<PlotResourceTypeMatches>(shared_from_this());
    // Linux XP2 RVA 0x2407620
    auto onResourceChanged = [weak](const GameCore::Map::Plot::Instance * plot,
                                    GameCore::ResourceTypes) {
        if (const auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    m_ResourceHarvestedHandle = parameters.GameEffects.GetSignals().OnResourceHarvested.Subscribe(onResourceChanged);
    return true;
}

// Linux XP2 RVA 0x238f810
void PlotResourceTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238f820
// Linux XP2 RVA 0x238f890
PlotResourceTypeMatches::~PlotResourceTypeMatches() {
    m_ResourceHarvestedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238f800
const char* PlotResourceTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238fb30
GameEffects::RequirementState PlotResourceTypeMatches::TestPlot(
    const GameCore::Map::Plot::Instance * plot) {
    auto resource = m_Resources.begin();
    const auto resourceEnd = m_Resources.end();
    while (resource != resourceEnd) {
        if (plot && plot->GetResourceType() == *resource) return GameEffects::RequirementState::Met;
        ++resource;
    }
    return GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x238fba0
void PlotResourceTypeMatches::OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceTypeMatches>> autoregPlotResourceTypeMatches;
}

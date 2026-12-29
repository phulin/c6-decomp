#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotResourceClassTypeMatches.h"
#include <cstring>
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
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
#include "au/GameEffects/Requirements/PlotResourceClassTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238f260
bool PlotResourceClassTypeMatches::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_ResourceClassType = arguments.GetStringValue("ResourceClassType", "");

    std::weak_ptr<PlotResourceClassTypeMatches> weak =
        std::static_pointer_cast<PlotResourceClassTypeMatches>(shared_from_this());
    // Linux XP2 RVA 0x2407480
    auto onResourceChanged = [weak](const GameCore::Map::Plot::Instance * plot,
                                    GameCore::ResourceTypes) {
        if (const auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    m_ResourceHarvestedHandle = parameters.GameEffects.GetSignals().OnResourceHarvested.Subscribe(onResourceChanged);
    return true;
}

// Linux XP2 RVA 0x238f250
void PlotResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238f520
// Linux XP2 RVA 0x238f590
PlotResourceClassTypeMatches::~PlotResourceClassTypeMatches() {
    m_ResourceHarvestedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238f240
const char* PlotResourceClassTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238f5b0
GameEffects::RequirementState PlotResourceClassTypeMatches::TestPlot(
    const GameCore::Map::Plot::Instance * plot) {
    auto resource = GameCore::Definitions::GetResourceDefinitions().At(
        static_cast<unsigned int>(plot->GetResourceType()));
    auto state = GameEffects::RequirementState::NotMet;
    if (resource && !std::strcmp(resource->GetResourceClassType(), m_ResourceClassType.c_str()))
        state = GameEffects::RequirementState::Met;
    return state;
}

// Linux XP2 RVA 0x238f630
void PlotResourceClassTypeMatches::OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceClassTypeMatches>> autoregPlotResourceClassTypeMatches;
}

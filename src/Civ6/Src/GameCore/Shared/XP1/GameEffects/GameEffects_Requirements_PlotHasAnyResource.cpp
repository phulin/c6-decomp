#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotHasAnyResource.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/PlotHasAnyResource.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c7540
void PlotHasAnyResource::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c7550
bool PlotHasAnyResource::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    std::weak_ptr<PlotHasAnyResource> weak =
        std::static_pointer_cast<PlotHasAnyResource>(shared_from_this());

    auto annexed =
        // Linux XP2 RVA 0x2418670
        [weak](GameCore::PlayerTypes, GameCore::City::Instance*,
               GameCore::Map::Plot::Instance* plot, GameCore::Player::CityID) {
            if (const auto self = weak.lock()) self->OnResourceChanged(plot);
        };
    auto harvested =
        // Linux XP2 RVA 0x2418810
        [weak](const GameCore::Map::Plot::Instance* plot, GameCore::ResourceTypes) {
            if (const auto self = weak.lock()) self->OnResourceChangedConst(plot);
        };
    auto ownerVisibility =
        // Linux XP2 RVA 0x24189b0
        [weak](GameCore::Player::Instance*, GameCore::ResourceTypes,
               const GameCore::Map::Plot::Instance* plot) {
            if (const auto self = weak.lock()) self->OnResourceChangedConst(plot);
        };

    auto& signals = parameters.GameEffects.GetSignals();
    m_PlotAnnexedHandle = signals.OnPlotAnnexed.Subscribe(annexed);
    m_ResourceHarvestedHandle = signals.OnResourceHarvested.Subscribe(harvested);
    m_PlayerResourcesPlotVisibilityChangedHandle =
        signals.OnPlayerResourcesPlotVisibilityChanged.Subscribe(ownerVisibility);
    return true;
}

// Linux XP2 RVA 0x23c7a40
GameEffects::RequirementState PlotHasAnyResource::TestPlot(
    const GameCore::Map::Plot::Instance* plot) {
    if (plot && plot->GetResourceType() != GameCore::ResourceTypes::NO_RESOURCE) {
        const auto owner = plot->GetOwner();
        if (owner != GameCore::PlayerTypes::NO_PLAYER &&
            GameCore::Context::Globals::GetPlayer(owner).GetResources().IsResourceVisible(
                plot->GetResourceType()))
            return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c7970
// Linux XP2 RVA 0x23c7a20
PlotHasAnyResource::~PlotHasAnyResource() {
    m_PlotAnnexedHandle.Unsubscribe();
    m_ResourceHarvestedHandle.Unsubscribe();
    m_PlayerResourcesPlotVisibilityChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c7530
const char* PlotHasAnyResource::GetTypeName() {
    return "REQUIREMENT_PLOT_HAS_ANY_RESOURCE";
}

// Linux XP2 RVA 0x23c7ab0
void PlotHasAnyResource::OnResourceChanged(GameCore::Map::Plot::Instance * plot) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x23c7b00
void PlotHasAnyResource::OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyResource>> autoregPlotHasAnyResource;
}

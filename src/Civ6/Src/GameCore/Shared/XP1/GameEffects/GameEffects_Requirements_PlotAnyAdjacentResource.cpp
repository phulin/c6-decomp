#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAnyAdjacentResource.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlotAnyAdjacentResource.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c5680
void PlotAnyAdjacentResource::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c5690
bool PlotAnyAdjacentResource::AdjacentPlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    std::weak_ptr<PlotAnyAdjacentResource> weak =
        std::static_pointer_cast<PlotAnyAdjacentResource>(shared_from_this());

    // Linux XP2 RVA 0x2417730
    auto plotAnnexed = [weak](GameCore::PlayerTypes, GameCore::City::Instance*,
                              GameCore::Map::Plot::Instance* plot, GameCore::Player::CityID) {
        if (auto self = weak.lock()) self->OnResourceChanged(plot);
    };
    // Linux XP2 RVA 0x24178d0
    auto resourceHarvested = [weak](const GameCore::Map::Plot::Instance* plot,
                                    GameCore::ResourceTypes) {
        if (auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    // Linux XP2 RVA 0x2417a70
    auto playerResourcesPlotVisibilityChanged =
        [weak](GameCore::Player::Instance*, GameCore::ResourceTypes,
               const GameCore::Map::Plot::Instance* plot) {
            if (auto self = weak.lock()) self->OnResourceChangedConst(plot);
        };

    auto& signals = parameters.GameEffects.GetSignals();
    m_PlotAnnexedHandle = signals.OnPlotAnnexed.Subscribe(plotAnnexed);
    m_ResourceHarvestedHandle = signals.OnResourceHarvested.Subscribe(resourceHarvested);
    m_PlayerResourcesPlotVisibilityChangedHandle =
        signals.OnPlayerResourcesPlotVisibilityChanged.Subscribe(
            playerResourcesPlotVisibilityChanged);
    return true;
}

// Linux XP2 RVA 0x23c5b80
GameEffects::RequirementState PlotAnyAdjacentResource::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance* center,
    const GameCore::Map::Plot::Instance* neighbor) {
    if (neighbor && neighbor->GetResourceType() != GameCore::ResourceTypes::NO_RESOURCE) {
        const auto owner = neighbor->GetOwner();
        if (owner != GameCore::PlayerTypes::NO_PLAYER) {
            const auto& resources = GameCore::Context::Globals::GetPlayer(owner).GetResources();
            if (resources.IsResourceVisible(center->GetResourceType())) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c5ab0
// Linux XP2 RVA 0x23c5b60
PlotAnyAdjacentResource::~PlotAnyAdjacentResource() {
    m_PlotAnnexedHandle.Unsubscribe();
    m_ResourceHarvestedHandle.Unsubscribe();
    m_PlayerResourcesPlotVisibilityChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c5670
const char* PlotAnyAdjacentResource::GetTypeName() {
    return "REQUIREMENT_PLOT_ANY_ADJACENT_RESOURCE";
}

// Linux XP2 RVA 0x23c5bf0
void PlotAnyAdjacentResource::OnResourceChanged(GameCore::Map::Plot::Instance * plot) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x23c5c40
void PlotAnyAdjacentResource::OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAnyAdjacentResource>> autoregPlotAnyAdjacentResource;
}

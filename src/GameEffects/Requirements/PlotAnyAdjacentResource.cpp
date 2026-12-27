#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "au/GameEffects/Requirements/PlotAnyAdjacentResource.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c5680
void PlotAnyAdjacentResource::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c5690
bool PlotAnyAdjacentResource::AdjacentPlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAnyAdjacentResource>> autoregPlotAnyAdjacentResource;
}

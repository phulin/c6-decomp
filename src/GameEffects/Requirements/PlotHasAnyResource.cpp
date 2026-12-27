#include "GameEffects/Requirements/PlotHasAnyResource.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/PlotHasAnyResource.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c7540
void PlotHasAnyResource::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c7550
bool PlotHasAnyResource::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotHasAnyResource.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyResource>> autoregPlotHasAnyResource;
}

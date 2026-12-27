#include "GameEffects/Requirements/PlotImprovedResourceClassTypeMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IPlayerInterface.hpp"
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
#include "au/GameEffects/Requirements/PlotImprovedResourceClassTypeMatches.cpp.h"

#include <cstring>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2641530
void PlotImprovedResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2641a90
// Linux XP2 RVA 0x2641bc0
PlotImprovedResourceClassTypeMatches::~PlotImprovedResourceClassTypeMatches() {
    m_ResourceHarvestedHandle.Unsubscribe();
    m_TileResourceVisibilityChangedEventHandle.Unsubscribe();
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2641520
const char* PlotImprovedResourceClassTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2641540
bool PlotImprovedResourceClassTypeMatches::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_ResourceClassType = args.GetStringValue("ResourceClassType", "");

    auto& signals = parameters.GameEffects.GetSignals();
    std::weak_ptr<PlotImprovedResourceClassTypeMatches> weak =
        std::static_pointer_cast<PlotImprovedResourceClassTypeMatches>(shared_from_this());
    auto onResourceHarvested = [weak](const GameCore::Map::Plot::Instance* plot,
                                      GameCore::ResourceTypes) {
        if (const auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    m_ResourceHarvestedHandle = signals.OnResourceHarvested.Subscribe(onResourceHarvested);

    auto onTileResourceVisibilityChanged =
        [this](GameCore::Player::Instance* const& player, const GameCore::ResourceTypes& resource) {
            OnTileResourceVisiblityChanged(player, resource);
        };
    m_TileResourceVisibilityChangedEventHandle =
        signals.OnTileResourceVisibilityChanged.Subscribe(onTileResourceVisibilityChanged);

    auto onImprovementConstructed =
        [this](const GameCore::Map::Plot::Instance* plot,
               const GameCore::ImprovementInitializationParameters& parameters) {
            OnImprovementConstructedOrDestroyed(plot, parameters.m_eType);
        };
    m_ImprovementConstructedEventHandle =
        signals.OnImprovementConstructed.Subscribe(onImprovementConstructed);

    auto onImprovementDestroyed =
        [this](const GameCore::Map::Plot::Instance* plot, GameCore::PlayerTypes,
               GameCore::ImprovementTypes improvement, bool) {
            OnImprovementConstructedOrDestroyed(plot, improvement);
        };
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(onImprovementDestroyed);

    auto onImprovementChanged =
        // Linux XP2 RVA 0x2642360
        [this](GameCore::Map::Plot::Instance* plot, GameCore::ImprovementTypes improvement) {
            OnImprovementConstructedOrDestroyed(plot, improvement);
        };
    m_ImprovementPillagedEventHandle = signals.OnImprovementPillaged.Subscribe(onImprovementChanged);
    m_ImprovementRepairedEventHandle = signals.OnImprovementRepaired.Subscribe(onImprovementChanged);
    return true;
}

// Linux XP2 RVA 0x2641be0
GameEffects::RequirementState PlotImprovedResourceClassTypeMatches::TestPlot(
    const GameCore::Map::Plot::Instance* plot) {
    auto state = GameEffects::RequirementState::NotMet;
    if (!plot) return state;

    if (plot->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return state;

    const auto& player = GameCore::Context::Globals::GetPlayer(plot->GetOwner());
    const auto& resources = player.GetResources();
    const auto resourceType = plot->GetResourceType();
    const auto visibleResourceType = resources.GetVisibleResource(resourceType);
    const auto* visibleResource = GameCore::Definitions::GetResourceDefinitions().Find(
        static_cast<uint32_t>(visibleResourceType));
    if (!visibleResource) return state;

    if (std::strcmp(visibleResource->GetResourceClassType(), m_ResourceClassType.c_str()) != 0)
        return state;

    if (plot->GetImprovementType() == GameCore::ImprovementTypes::NO_IMPROVEMENT) return state;
    if (plot->IsImprovementPillaged()) return state;

    const auto& definitions = GameCore::Definitions::GetImprovementDefinitions();
    const auto improvementType = plot->GetImprovementType();
    const auto* improvement = definitions.Find(static_cast<uint32_t>(improvementType));
    const auto& validResources = improvement->GetValidResources();
    const auto* resource = GameCore::Definitions::GetResourceDefinitions().Find(
        static_cast<uint32_t>(visibleResourceType));
    for (const auto* validResource : validResources) {
        if (!validResource) continue;
        const auto* referencedResource = validResource->GetResourceReference();
        if (referencedResource &&
            referencedResource->GetResourceTypeHash() == resource->GetResourceTypeHash()) {
            state = GameEffects::RequirementState::Met;
        }
    }
    return state;
}

// Linux XP2 RVA 0x2641d50
void PlotImprovedResourceClassTypeMatches::OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x2641da0
void PlotImprovedResourceClassTypeMatches::OnImprovementConstructedOrDestroyed(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::ImprovementTypes) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x2641df0
void PlotImprovedResourceClassTypeMatches::OnTileResourceVisiblityChanged(
    const GameEffects::PlayerReference& player,
    const GameCore::ResourceTypes&) {
    const auto* playerInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    if (playerInterface && playerInterface->GetPlayer()->GetID() == player->GetID()) SetState(true);
}

} // namespace GameEffects::Requirements

// The GameEffects allocator unit supplies this shared constructor.
extern template void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<
    GameEffects::ArgumentDefinition, const char*, const char*>(
        GameEffects::ArgumentDefinition*, const char*&&, const char*&&);

// XP2 emits this registration in the standalone requirement translation unit.
// The TypeInfo getters are external here, unlike in the GameEffects unity unit.
template class GameEffects::AutoRegister<GameEffects::IRequirementFactory,
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches>>;

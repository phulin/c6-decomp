#include "GameEffects/Requirements/PlotResourceVisible.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlotResourceVisible.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238fc80
void PlotResourceVisible::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238fbf0
// Linux XP2 RVA 0x238fc50
PlotResourceVisible::~PlotResourceVisible() {
    m_TileResourceVisibilityChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238fc70
const char* PlotResourceVisible::GetTypeName() {
    return "REQUIREMENT_PLOT_RESOURCE_VISIBLE";
}

// Linux XP2 RVA 0x238fc90
bool PlotResourceVisible::PlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_TileResourceVisibilityChangedEventHandle = signals.OnTileResourceVisibilityChanged.Subscribe(
        // Linux XP2 RVA 0x2407740
        [this](GameCore::Player::Instance* const& player, GameCore::ResourceTypes const& eResource) {
            OnTileResourceVisiblityChanged(player, eResource);
        });
    return true;
}


// Linux XP2 RVA 0x238fd40
GameEffects::RequirementState PlotResourceVisible::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    const auto* playerInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    if (!playerInterface) return GameEffects::RequirementState::NotMet;

    const auto* player = playerInterface->GetPlayer();
    const int plotIndex = plot->GetIndex();
    const auto& visibility = GameCore::Context::Globals::GetMap()->GetPlayerVisibility();
    return visibility.GetRevealedResourceType(player->GetID(), plotIndex) == GameCore::ResourceTypes::NO_RESOURCE
        ? GameEffects::RequirementState::NotMet
        : GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x238fdb0
void PlotResourceVisible::OnTileResourceVisiblityChanged(
    const GameEffects::PlayerReference& player,
    const GameCore::ResourceTypes&) {
    const auto* playerInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    if (playerInterface && playerInterface->GetPlayer()->GetID() == player->GetID()) SetState(true);
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotResourceVisible.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceVisible>> autoregPlotResourceVisible;
}

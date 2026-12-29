#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotResourceVisible.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotResourceVisible>> autoregPlotResourceVisible;
}

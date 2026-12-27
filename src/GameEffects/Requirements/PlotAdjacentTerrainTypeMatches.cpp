#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "au/GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c4c40
void PlotAdjacentTerrainTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c4e90
// Linux XP2 RVA 0x23c4ef0
PlotAdjacentTerrainTypeMatches::~PlotAdjacentTerrainTypeMatches() {
    m_PlotAnnexedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c4c30
const char* PlotAdjacentTerrainTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_TERRAIN_TYPE_MATCHES";
}

// Linux XP2 RVA 0x23c4c50
bool PlotAdjacentTerrainTypeMatches::AdjacentPlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eTerrainType = static_cast<GameCore::TerrainTypes>(arguments.GetDefinitionIndex(
        "TerrainType", GameCore::Definitions::GetTerrainDefinitions(), -1));

    auto& signals = parameters.GameEffects.GetSignals();
    std::weak_ptr<PlotAdjacentTerrainTypeMatches> weak =
        std::static_pointer_cast<PlotAdjacentTerrainTypeMatches>(shared_from_this());
    // Linux XP2 RVA 0x24172d0
    const auto onPlotAnnexed = [weak](GameCore::PlayerTypes, GameCore::City::Instance*,
                                      GameCore::Map::Plot::Instance* plot, GameCore::Player::CityID) {
        if (const auto locked = weak.lock()) locked->OnPlotChanged(plot);
    };
    m_PlotAnnexedHandle = signals.OnPlotAnnexed.Subscribe(onPlotAnnexed);
    return true;
}

// Linux XP2 RVA 0x23c4f30
void PlotAdjacentTerrainTypeMatches::OnPlotChanged(GameCore::Map::Plot::Instance * plot) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x23c4f10
RequirementState PlotAdjacentTerrainTypeMatches::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance*, const GameCore::Map::Plot::Instance* plot) {
    return plot->GetTerrainType() == m_eTerrainType
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>> autoregPlotAdjacentTerrainTypeMatches;
}

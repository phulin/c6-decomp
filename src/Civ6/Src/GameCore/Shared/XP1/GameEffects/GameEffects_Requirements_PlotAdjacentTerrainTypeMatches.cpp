#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentTerrainTypeMatches.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

    std::weak_ptr<PlotAdjacentTerrainTypeMatches> weak =
        std::static_pointer_cast<PlotAdjacentTerrainTypeMatches>(shared_from_this());
    // Linux XP2 RVA 0x24172d0
    const auto onPlotAnnexed = [weak](GameCore::PlayerTypes, GameCore::City::Instance*,
                                      GameCore::Map::Plot::Instance* plot, GameCore::Player::CityID) {
        if (const auto locked = weak.lock()) locked->OnPlotChanged(plot);
    };
    m_PlotAnnexedHandle = parameters.GameEffects.GetSignals().OnPlotAnnexed.Subscribe(onPlotAnnexed);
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>> autoregPlotAdjacentTerrainTypeMatches;
}

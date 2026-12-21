#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"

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

#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c5680
void PlotAnyAdjacentResource::GetTypeInfo(GameEffects::TypeInfo &) {}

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

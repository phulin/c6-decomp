#include "GameEffects/Requirements/PlotDistrictIsFunctioning.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IModifierObject.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c5ed0
// Linux XP2 RVA 0x23c5fa0
PlotDistrictIsFunctioning::~PlotDistrictIsFunctioning() {
    m_DistrictBuiltEventHandle.Unsubscribe();
    m_DistrictDestroyedEventHandle.Unsubscribe();
    m_DistrictPillagedEventHandle.Unsubscribe();
    m_DistrictRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c5c90
const char* PlotDistrictIsFunctioning::GetTypeName() {
    return "REQUIREMENT_PLOT_DISTRICT_IS_FUNCTIONING";
}

// Linux XP2 RVA 0x23c5ca0
void PlotDistrictIsFunctioning::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot contains a functioning district.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
}

// Linux XP2 RVA 0x23c6030
void PlotDistrictIsFunctioning::OnDistrictUpdated(const GameEffects::DistrictReference & district) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotLocation() == district->GetLocation()) Invalidate();
}

} // namespace GameEffects::Requirements

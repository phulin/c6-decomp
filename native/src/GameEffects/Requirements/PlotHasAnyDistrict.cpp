#include "GameEffects/Requirements/PlotHasAnyDistrict.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c6f10
// Linux XP2 RVA 0x23c6fe0
PlotHasAnyDistrict::~PlotHasAnyDistrict() {
    m_DistrictConstructedEventHandle.Unsubscribe();
    m_DistrictDestroyedEventHandle.Unsubscribe();
    m_DistrictPillagedEventHandle.Unsubscribe();
    m_DistrictRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c6c40
const char* PlotHasAnyDistrict::GetTypeName() {
    return "REQUIREMENT_PLOT_HAS_ANY_DISTRICT";
}

// Linux XP2 RVA 0x23c6c50
void PlotHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot has any active district.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("MustBeFunctioning")
        .Description("Require that the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

} // namespace GameEffects::Requirements

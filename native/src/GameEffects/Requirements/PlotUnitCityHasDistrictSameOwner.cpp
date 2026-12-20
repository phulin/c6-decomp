#include "GameEffects/Requirements/PlotUnitCityHasDistrictSameOwner.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c8b50
// Linux XP2 RVA 0x23c8c20
PlotUnitCityHasDistrictSameOwner::~PlotUnitCityHasDistrictSameOwner() {
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
    m_OnDistrictPillagedHandle.Unsubscribe();
    m_OnDistrictRepairedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c8750
const char* PlotUnitCityHasDistrictSameOwner::GetTypeName() {
    return "REQUIREMENT_PLOT_UNIT_CITY_HAS_DISTRICT_SAME_OWNER";
}

// Linux XP2 RVA 0x23c8760
void PlotUnitCityHasDistrictSameOwner::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test a unit's current plot is owned by a city that contains the provided district (or suitable replacement) with the same owner as the unit.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("DistrictType")
        .Description("The type of the district to check for.")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("ExactMatch")
        .Description("Whether or not the district must be an exact match or if it can be a replacement district.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("MustBeFunctioning")
        .Description("Require that the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

} // namespace GameEffects::Requirements

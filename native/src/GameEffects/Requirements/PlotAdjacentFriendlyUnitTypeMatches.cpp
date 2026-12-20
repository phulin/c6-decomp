#include "GameEffects/Requirements/PlotAdjacentFriendlyUnitTypeMatches.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238b030
// Linux XP2 RVA 0x238b090
PlotAdjacentFriendlyUnitTypeMatches::~PlotAdjacentFriendlyUnitTypeMatches() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238ae10
const char* PlotAdjacentFriendlyUnitTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238ae20
void PlotAdjacentFriendlyUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Determine if a unit adjacent to the subject's plot matches the provided unit type or replacements.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("UnitType")
        .Description("The unit type to match against.  Includes replacement types but not base types.")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
    info.Argument("IncludeCenter")
        .Description("Whether or not to include the center hex.")
        .ArgumentType("bool")
        .DefaultValue("false");
}

} // namespace GameEffects::Requirements

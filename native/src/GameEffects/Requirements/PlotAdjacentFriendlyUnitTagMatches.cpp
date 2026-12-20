#include "GameEffects/Requirements/PlotAdjacentFriendlyUnitTagMatches.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238a860
// Linux XP2 RVA 0x238a8d0
PlotAdjacentFriendlyUnitTagMatches::~PlotAdjacentFriendlyUnitTagMatches() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238a530
const char* PlotAdjacentFriendlyUnitTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TAG_MATCHES";
}

// Linux XP2 RVA 0x238a540
void PlotAdjacentFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Determine if a unit adjacent to the subject's plot matches the provided unit type or replacements.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("Tag")
        .Description("The tag to match against.")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("IncludeCenter")
        .Description("Whether or not to include the center hex.")
        .ArgumentType("bool")
        .DefaultValue("true");
}

} // namespace GameEffects::Requirements

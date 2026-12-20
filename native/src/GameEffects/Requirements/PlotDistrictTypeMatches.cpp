#include "GameEffects/Requirements/PlotDistrictTypeMatches.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IModifierObject.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c6a60
// Linux XP2 RVA 0x23c6b30
PlotDistrictTypeMatches::~PlotDistrictTypeMatches() {
    m_DistrictBuiltEventHandle.Unsubscribe();
    m_DistrictDestroyedEventHandle.Unsubscribe();
    m_DistrictPillagedEventHandle.Unsubscribe();
    m_DistrictRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c6680
const char* PlotDistrictTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_DISTRICT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x23c6690
void PlotDistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot contains the specified District or a comparable match.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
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
        .Description("Require the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23c6be0
void PlotDistrictTypeMatches::OnDistrictUpdated(const GameEffects::DistrictReference & district) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotLocation() == district->GetLocation()) Invalidate();
}

} // namespace GameEffects::Requirements

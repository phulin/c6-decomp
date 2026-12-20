#include "GameEffects/Requirements/PlotDistrictTagMatches.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IModifierObject.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c6480
// Linux XP2 RVA 0x23c6560
PlotDistrictTagMatches::~PlotDistrictTagMatches() {
    m_DistrictBuiltEventHandle.Unsubscribe();
    m_DistrictDestroyedEventHandle.Unsubscribe();
    m_DistrictPillagedEventHandle.Unsubscribe();
    m_DistrictRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c6090
const char* PlotDistrictTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_DISTRICT_TAG_MATCHES";
}

// Linux XP2 RVA 0x23c60a0
void PlotDistrictTagMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot contains a District with the provided tag.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("Tag")
        .Description("The tag to check that the district contains.")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("MustBeFunctioning")
        .Description("Require the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("false");
}

// Linux XP2 RVA 0x23c6620
void PlotDistrictTagMatches::OnDistrictUpdated(const GameEffects::DistrictReference & district) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotLocation() == district->GetLocation()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238e930
// Linux XP2 RVA 0x238e990
PlotNearCapital::~PlotNearCapital() {
    m_PlayerCapitalChanged.Unsubscribe();
}

// Linux XP2 RVA 0x238e880
const char* PlotNearCapital::GetTypeName() {
    return "REQUIREMENT_PLOT_NEAR_CAPITAL";
}

// Linux XP2 RVA 0x238e890
void PlotNearCapital::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Determine if distance between plot and capital is within a certain hex range.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Argument("MinDistance")
        .ArgumentType("int")
        .DefaultValue("0")
        .IsRequired();
    info.Argument("MaxDistance")
        .ArgumentType("int")
        .DefaultValue("999")
        .IsRequired();
}

} // namespace GameEffects::Requirements

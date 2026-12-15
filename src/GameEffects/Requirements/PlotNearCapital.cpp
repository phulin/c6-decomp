#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2548ae0
PlotNearCapital::PlotNearCapital(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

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

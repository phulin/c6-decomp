#include "c6/requirements/requirements_plot_near_capital.hpp"
#include "GameEffects/type_info.hpp"

namespace c6::requirements {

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

} // namespace c6::requirements

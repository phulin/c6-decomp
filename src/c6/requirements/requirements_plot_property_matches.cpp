#include "c6/requirements/requirements_plot_property_matches.hpp"
#include "c6/requirements/scenario.hpp"
#include "c6/fixed_point.hpp"
#include "c6/initialization/player_events.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x238ecb0
void PlotPropertyMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

namespace scenario_events = c6::modifiers::events;

// Linux XP2 RVA 0x238ef40
// Linux XP2 RVA 0x238efc0
PlotPropertyMatches::~PlotPropertyMatches() {
    if (m_PlotPropertyChangedEventHandle) m_PlotPropertyChangedEventHandle();
    if (m_UnitMovedEventHandle) m_UnitMovedEventHandle();
}

// Linux XP2 RVA 0x238ecc0
bool PlotPropertyMatches::OnInitialize(const c6::requirements::Parameters& parameters) {
    if (!data_) return false;
    if (!data_->Query<scenario_events::PlotInterface>(GetSubject())) return false;
    auto* unit = data_->Query<scenario_events::UnitInterface>(GetSubject());
    const auto args = data_->Arguments(parameters);
    m_propertyKey = initialization::MakeHash(args.GetStringValue("PropertyName", "").c_str());
    m_propertyMinimum = FixedPointT<8>::AsInt(args.GetNumericValue("PropertyMinimum", 0));
    if (m_PlotPropertyChangedEventHandle) m_PlotPropertyChangedEventHandle();
    if (m_UnitMovedEventHandle) m_UnitMovedEventHandle();
    auto& signals = data_->Game().GetSignals();
    m_PlotPropertyChangedEventHandle = signals.plot_property_changed.Subscribe(
        // Linux XP2 RVA 0x2407140
        [this](PlotCoord location, unsigned key, int change) { OnPlotPropertyChanged(location, key, change); });
    m_UnitMovedEventHandle = {};
    if (unit) {
        m_UnitMovedEventHandle = data_->movement.WhenUnitMoves(unit->GetUnitComponentId(),
            // Linux XP2 RVA 0x2407240
            [this](const initialization::StartingUnit&, PlotCoord, PlotCoord) { Invalidate(); });
    }
    return true;
}

// Linux XP2 RVA 0x238efe0
c6::requirements::State PlotPropertyMatches::Test() {
    auto* view = data_->Query<scenario_events::PlotInterface>(GetSubject());
    if (!view) return NeverMet;
    const auto* plot = view->GetPlot();
    if (!plot) return NotMet;
    const auto& properties = data_->objects.plots.plots.at(plot->index).GetDynamicProperties();
    const auto* value = properties.FindVariant(m_propertyKey);
    return value && value->AsInt() >= m_propertyMinimum ? Met : NotMet;
}

// Linux XP2 RVA 0x238f050
void PlotPropertyMatches::OnPlotPropertyChanged(PlotCoord location, unsigned, int) {
    auto* view = data_->Query<scenario_events::PlotInterface>(GetSubject());
    if (!view) return;
    const auto* plot = data_->objects.plots.map.GetPlot(location);
    if (plot && view->GetPlotIndex() == plot->index) Invalidate();
}

} // namespace c6::requirements

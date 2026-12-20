#include "GameEffects/Requirements/PlotPropertyMatches.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Requirements/Scenario.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace GameEffects::Requirements {

PlotPropertyMatches::PlotPropertyMatches(Simulation::Requirements::Scenario& data) : data_(&data) {}

// Linux XP2 RVA 0x238ecb0
void PlotPropertyMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

namespace scenario_events = Simulation::Modifiers::Events;

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238ef40
// Linux XP2 RVA 0x238efc0
PlotPropertyMatches::~PlotPropertyMatches() {
    if (m_PlotPropertyChangedEventHandle) m_PlotPropertyChangedEventHandle();
    if (m_UnitMovedEventHandle) m_UnitMovedEventHandle();
}

// Linux XP2 RVA 0x238ecc0
bool PlotPropertyMatches::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    if (!data_) return false;
    const auto subject = data_->Resolve(GetSubject());
    if (!subject || !subject->QueryInterface<IPlotInterface>()) return false;
    const auto* unit = subject->TryQueryInterface<IUnitInterface>();
    const auto args = data_->Arguments(parameters);
    m_propertyKey = GameCore::Utilities::MakeHash(args.GetStringValue("PropertyName", "").c_str());
    m_propertyMinimum = FixedPointT<8>::AsInt(args.GetNumericValue("PropertyMinimum", 0));
    if (m_PlotPropertyChangedEventHandle) m_PlotPropertyChangedEventHandle();
    if (m_UnitMovedEventHandle) m_UnitMovedEventHandle();
    auto& signals = data_->Game().GetSignals();
    m_PlotPropertyChangedEventHandle = signals.plot_property_changed.Subscribe(
        // Linux XP2 RVA 0x2407140
        [this](Simulation::PlotCoord location, unsigned key, int change) { OnPlotPropertyChanged(location, key, change); });
    m_UnitMovedEventHandle = {};
    if (unit) {
        m_UnitMovedEventHandle = data_->movement.WhenUnitMoves(unit->GetUnitComponentId(),
            // Linux XP2 RVA 0x2407240
            [this](const GameCore::Unit::Instance&, Simulation::PlotCoord, Simulation::PlotCoord) { Invalidate(); });
    }
    return true;
}

// Linux XP2 RVA 0x238efe0
GameEffects::RequirementState PlotPropertyMatches::Test() {
    const auto subject = data_->Resolve(GetSubject());
    const auto* view = subject ? subject->QueryInterface<IPlotInterface>() : nullptr;
    if (!view) return GameEffects::RequirementState::NeverMet;
    const auto* plot = data_->objects.plots.map.GetPlot(view->GetPlotIndex());
    if (!plot) return GameEffects::RequirementState::NotMet;
    const auto& properties = data_->objects.plots.plots.at(plot->index).GetDynamicProperties();
    const auto* value = properties.FindVariant(m_propertyKey);
    return value && value->AsInt() >= m_propertyMinimum ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238f050
void PlotPropertyMatches::OnPlotPropertyChanged(Simulation::PlotCoord location, unsigned, int) {
    const auto subject = data_->Resolve(GetSubject());
    const auto* view = subject ? subject->QueryInterface<IPlotInterface>() : nullptr;
    if (!view) return;
    const auto* plot = data_->objects.plots.map.GetPlot(location);
    if (plot && view->GetPlotIndex() == plot->index) Invalidate();
}

} // namespace GameEffects::Requirements

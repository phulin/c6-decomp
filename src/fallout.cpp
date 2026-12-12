#include "c6/fallout.hpp"

#include <algorithm>
#include <iterator>

namespace c6::world {

// Linux XP2 RVA 0x2752880
FalloutPlot::FalloutPlot() : turns(0), prevents_work(true) {}

// Linux XP2 RVA 0x29aaae0
Reactor::Reactor() : plot(-1), owner(-1), age(0), last_accident(-1) {}

// Linux XP2 RVA 0x29a85d0
void Fallout::OnMapInitialized() {
    plots.clear();
    plots.resize(map.GetPlotCount());
}

// Linux XP2 RVA 0x29a8650
void Fallout::Reset() {
    reactors.clear();
}

void Fallout::changed(PlotCoord location, FalloutPlot value) const {
    if (signal) signal(location, value.turns, value.prevents_work);
    if (report_change) report_change(location, value.turns, value.prevents_work);
}

// Linux XP2 RVA 0x29a8690
void Fallout::UpdateFallout() {
    const auto count = std::ssize(plots);
    for (Int i = 0; i < count; ++i) {
        if (plots.at(i).turns <= 0) continue;
        --plots[i].turns;
        const auto location = map.GetPlotXY(i);
        changed(location, plots[i]);
        const bool visible = revealed_state && revealed_state(i) == 2;
        if (report_visibility) report_visibility(location, visible ? 2 : 0);
    }
}

// Linux XP2 RVA 0x29a8830
void Fallout::UpdateNuclearReactorStatus() {
    for (auto& reactor : reactors) reactor.age = static_cast<Int>(reactor.age + 1u);
}

// Linux XP2 RVA 0x29a8870
bool Fallout::AddFallout(Int plot, Int turns) {
    if (plot < 0 || plot >= std::ssize(plots)) return false;
    const auto* tile = map.GetPlot(plot);
    if (!tile) return false;
    plots[plot].turns = std::max(plots[plot].turns, turns);
    changed(tile->location, plots[plot]);
    if (revealed_state && revealed_state(plot) == 2 && report_visibility)
        report_visibility(tile->location, 2);
    return true;
}

// Linux XP2 RVA 0x29a89f0
void Fallout::RemoveFallout(Int plot) {
    if (plot < 0 || plot >= std::ssize(plots)) return;
    plots[plot].turns = 0;
    changed(map.GetPlotXY(plot), plots[plot]);
}

// Linux XP2 RVA 0x29a8ac0
Fallout::Int Fallout::GetFalloutTurnsRemaining(Int plot) const {
    return plot >= 0 && plot < std::ssize(plots) ? plots[plot].turns : -1;
}

// Linux XP2 RVA 0x29a8b00
void Fallout::SetFalloutTurnsRemaining(Int plot, Int turns) {
    if (plot < 0 || plot >= std::ssize(plots)) return;
    if (turns <= 0) return RemoveFallout(plot);
    plots[plot].turns = turns;
    changed(map.GetPlotXY(plot), plots[plot]);
}

// Linux XP2 RVA 0x29a8c00
bool Fallout::GetFalloutPreventsWork(Int plot) const {
    return plot >= 0 && plot < std::ssize(plots) && plots[plot].turns > 0 && plots[plot].prevents_work;
}

// Linux XP2 RVA 0x29a8c40
void Fallout::SetFalloutPreventsWork(Int plot, bool value) {
    if (plot < 0 || plot >= std::ssize(plots) || plots[plot].prevents_work == value) return;
    plots[plot].prevents_work = value;
    changed(map.GetPlotXY(plot), plots[plot]);
}

// Linux XP2 RVA 0x29a8d40
bool Fallout::HasFallout(Int plot) const {
    return plot >= 0 && plot < std::ssize(plots) && plots[plot].turns > 0;
}

// Linux XP2 RVA 0x29a8d80
bool Fallout::HasFallout(PlotCoord location) const {
    const auto* plot = map.GetPlot(location);
    return plot && HasFallout(plot->index);
}

// Linux XP2 RVA 0x29a8dd0
Fallout::Int Fallout::GetFalloutDamage() const {
    const auto damage = GetFalloutDamageOverride();
    return damage == -1 ? base_damage : damage;
}

// Linux XP2 RVA 0x27526c0
Fallout::Int Fallout::GetFalloutDamageOverride() const {
    return damage_override;
}

// Linux XP2 RVA 0x2cb1c30
void Fallout::SetFalloutDamageOverride(Int value) {
    damage_override = value;
}

// Linux XP2 RVA 0x29a8e10
void Fallout::AddNuclearReactor(Int plot, Int owner) {
    if (plot < 0 || owner == -1) return;
    auto& entry = reactors.emplace_back();
    entry.plot = plot;
    entry.owner = owner;
}

// Linux XP2 RVA 0x29a8e70
void Fallout::RemoveNuclearReactor(Int plot) {
    if (plot < 0) return;
    const auto entry = std::ranges::find(reactors, plot, &Reactor::plot);
    if (entry != reactors.end()) reactors.erase(entry);
}

// Linux XP2 RVA 0x29a8ed0
bool Fallout::HasNuclearReactor(Int plot) const {
    return plot >= 0 && std::ranges::find(reactors, plot, &Reactor::plot) != reactors.end();
}

Fallout::Int Fallout::reactor_building() const {
    for (const auto& building : buildings) {
        if (building.reactor && building.index) return *building.index;
    }
    return -1;
}

// Linux XP2 RVA 0x29a8f30
void Fallout::ResetReactorAge(Int plot) {
    if (plot < 0) return;
    const auto entry = std::ranges::find(reactors, plot, &Reactor::plot);
    if (entry == reactors.end()) return;
    entry->age = 0;
    if (map.GetPlot(plot)) {
        const auto building = reactor_building();
        if (building != -1 && district_type && district_type(plot) != -1 &&
            is_city && !is_city(plot) && repair) repair(plot, building);
    }
    if (report_reset) report_reset(plot);
}

// Linux XP2 RVA 0x29a90b0
Fallout::Int Fallout::GetReactorAge(Int plot) const {
    if (plot < 0) return 0;
    const auto entry = std::ranges::find(reactors, plot, &Reactor::plot);
    return entry == reactors.end() ? 0 : entry->age;
}

// Linux XP2 RVA 0x29a9c20
void Fallout::SetReactorAccidentTurn(Int plot, Int turn) {
    if (plot < 0) return;
    const auto entry = std::ranges::find(reactors, plot, &Reactor::plot);
    if (entry != reactors.end()) entry->last_accident = turn;
}

// Linux XP2 RVA 0x2ceb110
Fallout::Int Fallout::GetReactorCount() const {
    return static_cast<Int>(reactors.size());
}

// Linux XP2 RVA 0x29aa4e0
const Reactor* Fallout::GetReactorByIndex(Int index) const {
    return index >= 0 && index < std::ssize(reactors) ? &reactors[index] : nullptr;
}

} // namespace c6::world

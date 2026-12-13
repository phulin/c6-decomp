#include "c6/fallout.hpp"

#include "c6/map_instance.hpp"
#include "c6/modifier_arguments.hpp"
#include "c6/player_events.hpp"
#include "c6/random_events.hpp"

#include <algorithm>
#include <iterator>

namespace c6::world {

// Linux XP2 RVA 0x2752880
FalloutPlot::FalloutPlot() : turns(0), prevents_work(true) {}

// Linux XP2 RVA 0x29aaae0
Reactor::Reactor() : plot(-1), owner(-1), age(0), last_accident(-1) {}

// Linux XP2 RVA 0x29a8210
const Fallout* Fallout::Get(const components::Game& game) {
    return dynamic_cast<const Fallout*>(game.GetComponentByIndex(game.fallout_index));
}

// Linux XP2 RVA 0x29a8230
Fallout* Fallout::Edit(components::Game& game) {
    return dynamic_cast<Fallout*>(game.EditComponentByIndex(game.fallout_index));
}

// Linux XP2 RVA 0x29a8660
Fallout* Fallout::GetInstance(components::Game& game) {
    return Edit(game);
}

// Linux XP2 RVA 0x29a8250
void Fallout::RegisterComponent(components::Game& game, const char* name, components::Factory factory) {
    game.fallout_index = game.RegisterComponent(name, std::move(factory));
    game.fallout_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x29a82d0
std::unique_ptr<Fallout> Fallout::CreateComponent(const Map& grid, initialization::Initializer& game) {
    auto manager = std::make_unique<Fallout>(grid);
    manager->parent = &game;
    return manager;
}

// Linux XP2 RVA 0x29a8340
Fallout::Fallout(const Map& grid) : map(grid) {}

// Linux XP2 RVA 0x29a84b0
Fallout::~Fallout() = default;

// Linux XP2 RVA 0x29a8510
void Fallout::operator delete(Fallout* manager, std::destroying_delete_t) noexcept {
    std::destroy_at(manager);
    ::operator delete(manager);
}

// Linux XP2 RVA 0x29a8530
void Fallout::Initialize() {
    signals = parent->signals;
    map_initialized = parent->GetSignals().map_initialized.Subscribe(
        [this](map::Instance* initialized) { OnMapInitialized(initialized); });
}

// Linux XP2 RVA 0x29a85d0
void Fallout::OnMapInitialized(const map::Instance* initialized) {
    plots.clear();
    plots.resize((initialized ? initialized->grid : map).GetPlotCount());
}

// Linux XP2 RVA 0x29a8620
void Fallout::Uninitialize() {
    plots.clear();
    map_initialized.Unsubscribe();
    signals.reset();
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

// Linux XP2 RVA 0x29a9110
Fallout::Int Fallout::GetReactorAge(const found_city::Record* city) const {
    if (!city) return 0;
    for (Int i = 0; i < std::ssize(city->buildings.entries); ++i) {
        const auto row = std::ranges::find(buildings, i, &Building::index);
        if (row == buildings.end() || !row->reactor) continue;
        const auto plot = city->buildings.GetBuildingLocation(i);
        if (plot >= 0) return GetReactorAge(plot);
    }
    return 0;
}

// Linux XP2 RVA 0x29a94b0
Fallout::Int Fallout::GetChanceOfNuclearAccident(const found_city::Record* city, Int minimum_severity,
    std::span<const random_events::Definition> events, Int setting, const religion::Rules& speed) const {
    const auto age = GetReactorAge(city);
    if (age <= 0) return 0;
    Int chance = 0;
    for (const auto& event : events) {
        if (event.effect_operator != random_events::nuclear_accident ||
            event.severity < minimum_severity || age <= event.min_turn_at_risk) continue;
        for (const auto& row : event.frequencies) {
            if (row.setting != setting) continue;
            const auto scale = speed.AdjustForGameSpeedInverted(256);
            const Int turns = Int((std::uint32_t(age) - event.min_turn_at_risk) << 8);
            const Int adjusted = Int((std::int64_t(scale) * turns) >> 8);
            const auto frequency = modifiers::LexicalConversion::ToQ8(row.occurrences);
            chance = std::max(chance, Int((std::int64_t(adjusted) * frequency) >> 8));
            break;
        }
    }
    return chance;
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

// Linux XP2 RVA 0x29aa450
void Fallout::GetFalloutData(FalloutPlot* buffer, std::uint32_t size) const {
    if (!buffer) return;
    const auto count = std::min(size, static_cast<std::uint32_t>(plots.size()));
    for (std::uint32_t i = 0; i < count; ++i) buffer[i] = plots[i];
}

// Linux XP2 RVA 0x29aa4c0
void Fallout::GetReactorData(std::vector<Reactor>& data) const {
    data = reactors;
}

} // namespace c6::world

#if 0 // XP2 scaffold
// GameCore::Game::Fallout::Instance
// XP2 pending 0x29aacc0
AutoVariableString c6::world::FalloutPlot::toString() const {
    throw "TODO: reconstruct 0x29aacc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Fallout::Manager
// XP2 pending 0x29aa2c0
bool c6::world::Fallout::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    throw "TODO: reconstruct 0x29aa2c0";
}
// XP2 pending 0x29aa440
bool c6::world::Fallout::InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    throw "TODO: reconstruct 0x29aa440";
}
// XP2 pending 0x29a9cc0
void c6::world::Fallout::SendNotification(const GameCore::City::Instance * pkCity, const GameCore::PlotCoord & kLocation, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost) {
    throw "TODO: reconstruct 0x29a9cc0";
}
// XP2 pending 0x29aa510
AutoVariableString c6::world::Fallout::toString() const {
    throw "TODO: reconstruct 0x29aa510";
}
#endif // XP2 scaffold

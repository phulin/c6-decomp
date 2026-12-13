#include "c6/improvement_capture.hpp"
#include "c6/builder.hpp"
#include "c6/production.hpp"
#include "c6/fortify.hpp"
#include "c6/unit_lifetime.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {

// Linux XP2 RVA 0x2696570
ObjectPairing::ObjectPairing() = default;

// Linux XP2 RVA 0x2696440
const ObjectPairing* ObjectPairing::Get(const components::Game& game) {
    return dynamic_cast<const ObjectPairing*>(game.GetComponentByIndex(game.pairing_index));
}

// Linux XP2 RVA 0x2696460
ObjectPairing* ObjectPairing::Edit(components::Game& game) {
    return dynamic_cast<ObjectPairing*>(game.EditComponentByIndex(game.pairing_index));
}


// Linux XP2 RVA 0x2696740
void ObjectPairing::Initialize(components::Game* parent) { game = parent; }

// Linux XP2 RVA 0x2696760
void ObjectPairing::Reset() {
    children.clear();
    parents.clear();
}

// Linux XP2 RVA 0x2696790
void ObjectPairing::DoTurn() noexcept {}

// Linux XP2 RVA 0x26967b0
bool ObjectPairing::AddChild(Key parent, Key child) {
    if (parent == invalid || child == invalid) return false;
    auto& list = children[parent.GetBits()];
    if (std::ranges::find(list, child) != list.end()) return false;
    list.push_back(child);
    parents[child.GetBits()] = parent;
    if (report) report(added, parent, child);
    return true;
}

// Linux XP2 RVA 0x26969d0
bool ObjectPairing::RemoveChild(Key parent, Key child) {
    if (parent == invalid || child == invalid) return false;
    auto row = children.find(parent.GetBits());
    if (row == children.end()) return false;
    auto& list = row->second;
    const auto it = std::ranges::find(list, child);
    if (it == list.end()) return false;
    list.erase(it);
    parents.erase(child.GetBits());
    if (report) report(removed, parent, child);
    return true;
}

// Linux XP2 RVA 0x2696b40
bool ObjectPairing::MoveChild(Key parent, Key child) {
    const auto previous = GetParent(child);
    if (previous == parent) return false;
    RemoveChild(previous, child);
    return AddChild(parent, child);
}

// Linux XP2 RVA 0x2696bb0
ObjectPairing::Key ObjectPairing::GetParent(Key child) const {
    if (child == invalid) return invalid;
    const auto it = parents.find(child.GetBits());
    return it == parents.end() ? invalid : it->second;
}

// Linux XP2 RVA 0x2696c70
const std::vector<ObjectPairing::Key>& ObjectPairing::GetChildren(Key parent) const {
    static const std::vector<Key> empty;
    if (parent == invalid) return empty;
    const auto it = children.find(parent.GetBits());
    return it == children.end() ? empty : it->second;
}

// Linux XP2 RVA 0x2696d60
std::int32_t ObjectPairing::GetNumChildren(Key parent) const {
    return static_cast<std::int32_t>(GetChildren(parent).size());
}

// Linux XP2 RVA 0x20bcfa0
bool CaptureDistrict::IsMarkedForDelete() const noexcept {
    return marked_for_delete;
}

// Linux XP2 RVA 0x291f5a0
std::int32_t CaptureDistrict::GetAirSlots() const noexcept {
    const auto modifier = district ? district->air_slots_modifier : extra_air_slots;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(air_slots) + modifier);
}

// Linux XP2 RVA 0x26b11a0
std::int32_t CaptureDefinition::GetAirSlots() const noexcept {
    return air_slots;
}

// Linux XP2 RVA 0x26b11b0
NotificationTarget CapturePlot::GetImprovementID(std::int32_t index) const noexcept {
    return {static_cast<std::int16_t>(improvement_owner), 0x46, static_cast<std::uint32_t>(index)};
}

// Linux XP2 RVA 0x20e0990
std::span<const ImprovementCapture::Id> ImprovementCapture::GetImprovementPlots() const noexcept {
    return improvements ? improvements->improved : improvement_plots;
}

void ImprovementCapture::BindUnits(unit_lifetime::Manager& manager) {
    if (&map != manager.world.grants.game.map || &pairing != &manager.pairings)
        throw std::invalid_argument("capture requires the unit manager's map and pairings");
    units = &manager;
}

namespace {
// Both occupation queries read the live layer each time, including after rebase.
template<class Visitor>
bool visit_occupants(const ImprovementCapture& capture, std::int32_t index, Visitor visit) {
    const auto* plot = capture.map.GetPlot(index);
    if (!plot) return false;
    if (auto* manager = capture.units) {
        const auto& grants = manager->world.grants;
        for (auto key : grants.occupants.GetUnits(plot->location, 0)) {
            const auto* unit = manager->EditUnit(key);
            if (!unit || unit->health.delayed_death) continue;
            const auto& player = grants.players.at(unit->GetOwner());
            if (visit(unit->GetOwner(), player.movement.units.at(unit->GetID()))) return true;
        }
    } else if (auto it = capture.plots.find(index); it != capture.plots.end()) {
        for (const auto* unit : it->second.layer_zero) {
            if (unit && !unit->IsDelayedDeath() && visit(unit->health.owner, unit->movement)) return true;
        }
    }
    return false;
}
} // namespace

// Linux XP2 RVA 0x2bee850
bool ImprovementCapture::IsOccupiedByEnemy(Id index, bool major_only) const {
    return visit_occupants(*this, index, [&](Id owner, const movement::Unit& unit) {
        return fortify::IsCombat(unit) && at_war(owner) && (!major_only || major);
    });
}

// Linux XP2 RVA 0x2b1d1d0
bool ImprovementCapture::IsOccupiedByEnemy(Id index) const {
    const bool owns = improvements ? improvements->OwnsImprovementAtPlot(index)
                                   : std::ranges::find(improvement_plots, index) != improvement_plots.end();
    return owns && IsOccupiedByEnemy(index, true);
}

// Linux XP2 RVA 0x2b1d270
ImprovementCapture::Id ImprovementCapture::GetOccupyingPlayer(Id index) const {
    Id result = -1;
    for (auto plot : GetImprovementPlots()) {
        if (plot != index) continue;
        visit_occupants(*this, index, [&](Id owner, const movement::Unit&) {
            result = owner;
            return false;
        });
    }
    return result;
}

// Linux XP2 RVA 0x2bebea0
void ImprovementCapture::HandleImprovementVisResets(Id) noexcept {}

// Linux XP2 RVA 0x2bef760
void ImprovementCapture::ExecuteForcedUnitRebase(std::span<const NotificationTarget> children,
                                                PlotCoord location) {
    for (auto child : children) {
        if (child.GetType() != 1) continue;
        auto* live = units ? units->EditUnit({child.owner, child.id}) : nullptr;
        if (units && !live) continue;
        auto* unit = find_unit(live ? unit_lifetime::GetComponentID(*live) : child);
        if (live && (!unit || &unit->health != &live->health || &unit->operations != &live->operations ||
                     &unit->movement != &units->world.grants.players.at(live->owner).movement.units.at(live->id)))
            throw std::invalid_argument("rebase requires the live child and its movement state");
        if (!unit) continue;
        const auto* plot = map.GetPlot(location);
        if (!plot) throw std::invalid_argument("invalid aircraft base location");
        if (try_rebase(*unit, *plot, true)) continue;
        notify(unit->health.owner, 0xf9daff70, location);
        if (live) {
            units->Kill(live, true, -1);
            unit->location = live->GetLocation();
            if (!unit->location.IsValid()) unit->plot = nullptr;
        } else {
            kill(*unit, true, -1);
        }
    }
}

// Linux XP2 RVA 0x2bef910
void ImprovementCapture::ExecuteForcedUnitRebase(NotificationTarget parent, PlotCoord location) {
    const auto snapshot = pairing.GetChildren(parent);
    ExecuteForcedUnitRebase(snapshot, location);
}

// Linux XP2 RVA 0x2bef9a0
void ImprovementCapture::ExecuteForcedUnitRebase() {
    for (const auto& district : districts) {
        if (!district.complete || district.GetAirSlots() <= 0 || !district.has_city) continue;
        if (!district.pillaged && !IsOccupiedByEnemy(district.plot, true)) continue;
        ExecuteForcedUnitRebase(district.key, map.GetPlotXY(district.plot));
    }
    for (auto index : GetImprovementPlots()) {
        const auto* plot = map.GetPlot(index);
        auto it = plots.find(index);
        if (!plot || it == plots.end()) continue;
        const auto& site = it->second;
        const auto def = definitions.find(site.type);
        if (def == definitions.end() || def->second.GetAirSlots() <= 0) continue;
        if (!site.pillaged && !IsOccupiedByEnemy(index)) continue;
        const auto key = site.GetImprovementID(index);
        if (key != pairing.GetParent(key)) ExecuteForcedUnitRebase(key, plot->location);
    }
}

// Linux XP2 RVA 0x2beb930
void ImprovementCapture::ExecuteImprovementCaptures() {
    // XP2 saves the original end once. Builder writes can erase a plot and
    // shift the rest down. Reacquire the storage instead of reading past it.
    const auto count = GetImprovementPlots().size();
    for (std::size_t i = 0; i < count && i < GetImprovementPlots().size(); ++i) {
        const auto index = GetImprovementPlots()[i];
        const auto* plot = map.GetPlot(index);
        const auto it = plots.find(index);
        if (!plot || it == plots.end()) continue;
        auto& site = it->second;
        const Id type = site.type;
        const auto def = definitions.find(type);
        if (def == definitions.end() || !def->second.outside_territory ||
            !def->second.capturable || !IsOccupiedByEnemy(index)) continue;

        if (def->second.GetAirSlots() > 0) {
            const auto key = site.GetImprovementID(index);
            if (key != pairing.GetParent(key)) ExecuteForcedUnitRebase(key, plot->location);
        }
        const auto owner = GetOccupyingPlayer(index);
        if (site.has_owning_city || owner == -1) continue;
        site.type = site.improvement_owner = -1;
        if (set_improvement) set_improvement(plot->location, -1, -1, -1, false);
        site.type = type;
        site.improvement_owner = owner;
        if (set_improvement) set_improvement(plot->location, type, owner, -1, false);
    }
}

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::ObjectPairing::Manager
// XP2 pending 0x2696480
void c6::ObjectPairing::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2696480";
}
// XP2 pending 0x2696500
GameCore::ObjectPairing::Manager * c6::ObjectPairing::CreateComponent() {
    throw "TODO: reconstruct 0x2696500";
}
// XP2 pending 0x26966e0
c6::ObjectPairing::~ObjectPairing() {
    throw "TODO: reconstruct 0x26966e0";
}
// XP2 pending 0x2696720
c6::ObjectPairing::~ObjectPairing() {
    throw "TODO: reconstruct 0x2696720";
}
// XP2 pending 0x2696750
void c6::ObjectPairing::Uninitialize() {
    throw "TODO: reconstruct 0x2696750";
}
// XP2 pending 0x26967a0
GameCore::ObjectPairing::Manager & c6::ObjectPairing::GetInstance() {
    throw "TODO: reconstruct 0x26967a0";
}
// XP2 pending 0x2696df0
AutoVariableString c6::ObjectPairing::toString() const {
    throw "TODO: reconstruct 0x2696df0";
}
#endif // XP2 scaffold

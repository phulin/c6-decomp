#include "c6/improvement_capture.hpp"
#include "c6/production.hpp"
#include "c6/fortify.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {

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
    return improvement_plots;
}

// Linux XP2 RVA 0x2bee850
bool ImprovementCapture::IsOccupiedByEnemy(Id index, bool major_only) const {
    const auto it = plots.find(index);
    if (!map.GetPlot(index) || it == plots.end()) return false;
    for (const auto* unit : it->second.layer_zero) {
        if (unit && !unit->IsDelayedDeath() && fortify::IsCombat(unit->movement) &&
            at_war(unit->health.owner) && (!major_only || major)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b1d1d0
bool ImprovementCapture::IsOccupiedByEnemy(Id index) const {
    return std::ranges::find(improvement_plots, index) != improvement_plots.end() &&
           IsOccupiedByEnemy(index, true);
}

// Linux XP2 RVA 0x2b1d270
ImprovementCapture::Id ImprovementCapture::GetOccupyingPlayer(Id index) const {
    Id result = -1;
    for (auto plot : improvement_plots) {
        if (plot != index || !map.GetPlot(index)) continue;
        const auto it = plots.find(index);
        if (it == plots.end()) continue;
        for (const auto* unit : it->second.layer_zero) {
            if (unit && !unit->IsDelayedDeath()) result = unit->health.owner;
        }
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
        auto* unit = find_unit(child);
        if (!unit) continue;
        const auto* plot = map.GetPlot(location);
        if (!plot) throw std::invalid_argument("invalid aircraft base location");
        if (try_rebase(*unit, *plot, true)) continue;
        notify(unit->health.owner, 0xf9daff70, location);
        kill(*unit, true, -1);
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
    for (auto index : GetImprovementPlots()) {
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

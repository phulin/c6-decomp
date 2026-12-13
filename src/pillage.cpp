#include "c6/pillage.hpp"
#include "c6/player_events.hpp"

#include "c6/district_placement.hpp"
#include "c6/fallout.hpp"
#include "c6/found_city.hpp"
#include "c6/plot_yield.hpp"
#include "c6/turn.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {
namespace {

using Index = std::int32_t;

void SetDomain(const PillageEffects& effects, Index plot, Index mask, bool valid) {
    if (static_cast<std::size_t>(plot) < effects.plots.size())
        effects.plots[plot].SetDomainValid(mask, valid);
}

} // namespace

Index CityBuildQueue::PillageRepairPercent() const {
    if (effects.pillage && effects.pillage->building_repair_percent)
        return *effects.pillage->building_repair_percent;
    return effects.districts ? effects.districts->repair_percent : DistrictProduction::default_repair_percent;
}

// Linux XP2 RVA 0x2864ba0
void CityBuildings::SetPillaged(Index index, bool value, bool force, Index player,
    CityBuildQueue& queue, Index cost) {
    if (static_cast<std::size_t>(index) >= entries.size() || (IsPillaged(index) == value && !force)) return;
    const auto* effects = queue.effects.pillage;
    const auto* districts = queue.effects.districts;
    const auto* map = effects ? &effects->map : districts ? &districts->world.map : nullptr;
    const auto plot = GetBuildingLocation(index);
    // Unbound production fixtures supply prevalidated locations.
    if ((!effects || effects->editable_map) && (map ? map->GetPlot(plot) != nullptr : plot >= 0)) {
        entries[index].pillaged = value;
        const auto percent = value ? static_cast<Index>(100LL - queue.PillageRepairPercent()) : 100;
        queue.SetBuildingPercentComplete(index, cost, percent);
        if (value && player != -1 && effects && effects->notify)
            effects->notify({ProductionKind::building, index}, plot, player);
        if (effects && effects->bridge && effects->bridge(index)) SetDomain(*effects, plot, 4, !value);
    }
    // Even a missing plot reaches the signal. A subscriber can change the reported location.
    if (effects && effects->building_changed) effects->building_changed(index, value);
    const auto location = GetBuildingLocation(index);
    if (effects && effects->report_building) effects->report_building(index, location, value);
    if (effects && effects->update_appeal) effects->update_appeal(location);
    else if (districts && districts->update_appeal) districts->update_appeal(location);
}

// Linux XP2 RVA 0x2886dc0
void DistrictWork::SetPillaged(bool value) noexcept {
    state.pillaged = value;
    if (combat) combat->pillaged = value;
    if (state.instance) state.defensible = district_placement::IsDefensible(*this);
}

// Linux XP2 RVA 0x291eb20
bool DistrictWork::IsPillaged() const noexcept {
    return state.pillaged;
}

// Linux XP2 RVA 0x1fe57d0
Index DistrictWork::GetType() const noexcept {
    return state.type;
}

// Linux XP2 RVA 0x2002c90
PlotCoord DistrictWork::GetLocation(const Map& map) const {
    return location ? *location : map.GetPlotXY(plot);
}

// Linux XP2 RVA 0x291e640
const Map::Plot* DistrictWork::GetPlot(const Map& map) const {
    return map.GetPlot(GetLocation(map));
}

// Linux XP2 RVA 0x270bb90
bool IsHash(std::uint32_t id) noexcept {
    return id > 0x7ff;
}

// Linux XP2 RVA 0x2954e30
Index DistrictTypeIndex(std::span<const ZoningDefinition> definitions, Index type) {
    const auto id = static_cast<std::uint32_t>(type);
    if (id < definitions.size()) return type;
    if (!IsHash(id)) return -1;
    const auto found = std::ranges::find(definitions, id, &ZoningDefinition::hash);
    return found == definitions.end() ? -1 : static_cast<Index>(found - definitions.begin());
}

// Linux XP2 RVA 0x2951a30
Index PlayerDistrictProduction::GetDistrictIndex(Index type) const {
    return DistrictTypeIndex(definitions, type);
}

// Linux XP2 RVA 0x28852f0
DistrictWork* DistrictProduction::GetDistrict(Index type, bool replacements) const {
    const auto index = player.GetDistrictIndex(type);
    if (index == -1) return nullptr;
    for (auto* district : districts) {
        if (!district || district->GetType() == index) return district;
        if (replacements && world.defs.AreSameOrReplacement(district->GetType(), index)) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28858b0
const DistrictWork* DistrictProduction::GetDistrictAt(PlotCoord location) const {
    for (const auto* district : districts)
        if (district && district->GetLocation(world.map) == location) return district;
    return nullptr;
}

// Linux XP2 RVA 0x2885940
bool DistrictProduction::IsPillaged(Index type, PlotCoord location) const {
    if (player.GetDistrictIndex(type) == -1) return false;
    const auto* district = GetDistrictAt(location);
    return district && IsPillaged(district);
}

// Linux XP2 RVA 0x2885870
bool DistrictProduction::IsComplete(Index type, PlotCoord location) const {
    if (player.GetDistrictIndex(type) == -1) return false;
    const auto* district = GetDistrictAt(location);
    return district && district->state.complete;
}

// Linux XP2 RVA 0x2885b80
DistrictWork* DistrictProduction::EditDistrictAt(PlotCoord location) const {
    for (auto* district : districts) {
        if (district && location == district->GetLocation(world.map)) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2885b20
void DistrictProduction::SetPillaged(Index type, PlotCoord location, bool value, Index actor,
    Index transfer, CityBuildQueue& queue) {
    if (player.GetDistrictIndex(type) == -1) return;
    if (auto* district = EditDistrictAt(location)) SetPillaged(district, value, actor, transfer, queue);
}

// Linux XP2 RVA 0x2885c00
void DistrictProduction::SetPillaged(DistrictWork* district, bool value, Index actor,
    Index transfer, CityBuildQueue& queue) {
    if (!district) return;
    if (queue.effects.districts != this) throw std::invalid_argument("district queue belongs to another city");
    const auto index = district->GetType();
    district->SetPillaged(value);
    const bool defined = static_cast<std::size_t>(index) < player.definitions.size();
    const bool canal = defined && player.definitions[index].canal;
    const auto percent = queue.OnDistrictPillagedStateChanged(district);
    const auto* effects = queue.effects.pillage;
    if (canal) {
        if (effects) SetDomain(*effects, district->plot, 1, !value);
        if (value && effects && effects->disable_canal) effects->disable_canal(district->plot);
        if (!value && enable_canal) enable_canal(district->plot);
    }
    if (value) {
        if (transfer == -1 && sites)
            sites->world.terrain.builder.game.grants.game.GetSignals().district_pillaged.Emit(district);
        if (transfer == -1 && effects && effects->district_pillaged) effects->district_pillaged(*district);
        if (actor != -1 && defined && effects && effects->notify)
            effects->notify({ProductionKind::district, index}, district->plot, actor);
    } else {
        if (district->combat) district->combat->contaminated = false;
        if (const auto* plot = district->GetPlot(world.map)) {
            if (effects && effects->fallout) effects->fallout->RemoveFallout(plot->index);
            else if (remove_fallout) remove_fallout(plot->index);
        }
        if (transfer == -1 && sites)
            sites->world.terrain.builder.game.grants.game.GetSignals().district_repaired.Emit(district);
        if (transfer == -1 && repaired) repaired(*district);
    }
    if (report) report(DistrictEvent::repair, index, district->plot, percent);
    if (effects && effects->update_appeal) effects->update_appeal(district->plot);
    else if (update_appeal) update_appeal(district->plot);
}

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::HashID
// XP2 pending 0x264cca0
GameCore::HashID::HashID(uint id) {
    throw "TODO: reconstruct 0x264cca0";
}
// XP2 pending 0x27807f0
GameCore::HashID::HashID(int id) {
    throw "TODO: reconstruct 0x27807f0";
}
// XP2 pending 0x2d98960
bool GameCore::HashID::IsValid() const {
    throw "TODO: reconstruct 0x2d98960";
}
// XP2 pending 0x2817890
void GameCore::HashID::SetInvalid() {
    throw "TODO: reconstruct 0x2817890";
}
// XP2 pending 0x270bba0
GameCore::HashID::operator unsigned int() const {
    throw "TODO: reconstruct 0x270bba0";
}
#endif // XP2 scaffold

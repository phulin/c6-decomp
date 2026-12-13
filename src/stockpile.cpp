#include "c6/stockpile.hpp"
#include "c6/found_city.hpp"

#include "c6/power.hpp"
#include "c6/unit_activation.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace c6 {
namespace {

using Int = std::int32_t;
using Wide = std::int64_t;
using Kind = ResourceOwnership;

Int Add(Int lhs, Int rhs) {
    return static_cast<Int>(Wide{lhs} + rhs);
}

Int ToQ8(Int value) {
    return static_cast<Int>(Wide{value} * 256);
}

bool ValidKind(Kind kind) {
    return kind >= Kind::Owned && kind <= Kind::Exported;
}

}  // namespace

PlayerResources::PlayerResources(Economic economic, std::vector<std::optional<ResourceConsumption>> consumption,
                                 std::span<const ResourceDefinition> definitions)
    : economic_(economic), consumption_(std::move(consumption)), definitions_(definitions),
      stock_(consumption_.size()), accounts_(consumption_.size()) {
    if (!definitions.empty() && definitions.size() != consumption_.size())
        throw std::invalid_argument("resource definition and consumption counts differ");
    (void)economic_.AdjustForGameSpeed(0);
}

bool PlayerResources::Valid(Int id) const noexcept {
    return id >= 0 && static_cast<std::size_t>(id) < accounts_.size();
}

bool PlayerResources::HasDefinition(Int id) const noexcept {
    return Valid(id) && (definitions_.empty() || definitions_[id].present);
}

bool PlayerResources::Accumulates(Int id) const {
    return HasDefinition(id) && consumption_[id] && consumption_[id]->accumulate;
}

bool PlayerResources::HasPositiveStockpileCap(Int id) const {
    return HasDefinition(id) && consumption_[id] && consumption_[id]->stockpile_cap > 0;
}

// Linux XP2 RVA 0x242c590
void PlayerResources::ChangePreventHarvestResource(Int delta) noexcept {
    prevent_harvest_ = Add(prevent_harvest_, delta);
}

// Linux XP2 RVA 0x2bcd360
bool PlayerResources::IsPreventHarvestResource() const noexcept { return prevent_harvest_ > 0; }

// Linux XP2 RVA 0x2b6cf70
Int PlayerResources::GetResourceAmount(Int id, Kind kind, bool subtract_reserved) const noexcept {
    if (!Valid(id) || !ValidKind(kind)) return 0;
    const Int amount = stock_[id].amounts[static_cast<Int>(kind)];
    if (kind == Kind::Owned && subtract_reserved)
        return Add(amount, -std::max(0, GetReservedResourceAmount(id)));
    return amount;
}

// Linux XP2 RVA 0x2b6cf50
bool PlayerResources::HasResource(Int id, Kind kind) const noexcept {
    return GetResourceAmount(id, kind) > 0;
}

// Linux XP2 RVA 0x2b6d030
Int PlayerResources::GetAvailableResourceAmount(Int id, bool subtract_reserved) const noexcept {
    return Add(GetResourceAmount(id, Kind::Owned, subtract_reserved),
               GetResourceAmount(id, Kind::Imported, subtract_reserved));
}

// Linux XP2 RVA 0x2b6d0f0
std::vector<Int> PlayerResources::GetAvailableResourceAmounts() const {
    std::vector<Int> result(accounts_.size());
    for (Int id = 0; Valid(id); ++id) {
        if (!HasDefinition(id)) continue;
        const Int available = GetAvailableResourceAmount(id);
        const Int cap = GetResourceStockpileCap(id);
        result[id] = cap > 0 ? std::min(available, cap) : available;
    }
    return result;
}

// Linux XP2 RVA 0x2b6d820
void PlayerResources::ChangeResourceAmount(Int id, Kind kind, Int delta, const ResourceEffects& effects) {
    if (!ValidKind(kind) || !HasDefinition(id)) return;
    const bool accumulate = Accumulates(id);
    if (accumulate && kind != Kind::Owned) return;
    auto& amount = stock_[id].amounts[static_cast<Int>(kind)];
    amount = Add(amount, delta);
    if (accumulate) amount = std::max(0, amount);
    if (effects.game_present) {
        if (!effects.uninitializing) RefreshLuxuries(effects);
        if (effects.amount_changed) effects.amount_changed(id, kind, delta);
    }
    if (effects.report_change) effects.report_change(id);
}

// Linux XP2 RVA 0x2b6da40
void PlayerResources::ChangeFreeResources(Int id, Int delta, const ResourceEffects& effects) {
    ChangeResourceAmount(id, Kind::Owned, delta, effects);
}

// Linux XP2 RVA 0x2b6cff0
Int PlayerResources::GetReservedResourceAmount(Int id) const noexcept {
    return Valid(id) ? stock_[id].reserved : 0;
}

// Linux XP2 RVA 0x2b710b0
void PlayerResources::ChangeReservedResourceAmount(Int id, Int delta) {
    if (Valid(id)) stock_[id].reserved = std::max(0, Add(stock_[id].reserved, delta));
}

// Linux XP2 RVA 0x2b6d200
Int PlayerResources::GetResourceStockpileCap(Int id) const {
    if (!HasDefinition(id) || !consumption_[id]) return 0;
    const Int adjusted = economic_.AdjustForGameSpeed(ToQ8(consumption_[id]->stockpile_cap)) >> 8;
    return Add(adjusted, accounts_[id].cap_modifier);
}

// Linux XP2 RVA 0x2b71210
void PlayerResources::ChangeResourceStockpileCapModifier(Int id, Int delta) {
    if (!Valid(id)) return;
    const Int adjusted = economic_.AdjustForGameSpeed(ToQ8(delta)) >> 8;
    accounts_[id].cap_modifier = Add(accounts_[id].cap_modifier, adjusted);
}

// Linux XP2 RVA 0x2b70450
Int PlayerResources::GetExtraAccumulationModifier(Int id) const {
    return Valid(id) ? accounts_[id].extra : 0;
}

// Linux XP2 RVA 0x2b711e0
void PlayerResources::ChangeExtraAccumulationModifier(Int id, Int delta) {
    if (Valid(id)) accounts_[id].extra = Add(accounts_[id].extra, delta);
}

// Linux XP2 RVA 0x2b6d560
Int PlayerResources::GetResourceImportedExtracted(Int id) const {
    return Valid(id) ? accounts_[id].imported : 0;
}

// Linux XP2 RVA 0x2b6dae0
void PlayerResources::ChangeImportResourceExtracted(Int id, Int delta) {
    if (Valid(id)) accounts_[id].imported = Add(accounts_[id].imported, delta);
}

// Linux XP2 RVA 0x2b6db80
Int PlayerResources::GetFreeResourcesExtracted(Int id) const {
    return Valid(id) ? accounts_[id].free : 0;
}

// Linux XP2 RVA 0x2b6db30
void PlayerResources::ChangeFreeResourcesExtracted(Int id, Int delta) {
    if (Valid(id)) accounts_[id].free = Add(accounts_[id].free, delta);
}

// Linux XP2 RVA 0x20a12c0
Int PlayerResources::GetResourceAccumulationPerTurn(Int id) const {
    return Valid(id) ? accounts_[id].accumulated_q8 : 0;
}

// Linux XP2 RVA 0x2b6d090
void PlayerResources::ChangeAccumulatedResourcesPerTurn(Int id, Int delta) {
    if (Valid(id)) accounts_[id].accumulated_q8 = Add(accounts_[id].accumulated_q8, ToQ8(delta));
}

// Linux XP2 RVA 0x2b74d60
std::optional<Int> ResourceConsumption::GetTechnologyReference() const noexcept {
    return obsolete_tech;
}

// Linux XP2 RVA 0x2b70200
bool PlayerResources::IsObsolete(Int id, const ResourceEffects& effects) const {
    if (!HasDefinition(id) || !consumption_[id]) return false;
    const auto tech = consumption_[id]->GetTechnologyReference();
    if (tech && effects.has_tech) (void)effects.has_tech(*tech);
    // XP2 clears the result even after calling HasTech.
    return false;
}

// Linux XP2 RVA 0x2b74d20
Int ResourceCity::GetExtraAccumulationModifier() const noexcept {
    return live ? live->extra : extra;
}

// Linux XP2 RVA 0x2b74d30
Int ResourceCity::GetExtraAccumulationSpecificResourceModifier(Int type) const noexcept {
    const auto values = live ? std::span<const Int>{live->specific_modifiers} : specific_modifiers;
    return type >= 0 && std::cmp_less(type, values.size()) ? values[type] : 0;
}

// Linux XP2 RVA 0x2b74d50
Int ResourceCity::GetExtraAccumulationForStrategicDiversityModifier() const noexcept {
    return live ? live->diversity_bonus : diversity_bonus;
}

// Linux XP2 RVA 0x21d5f70
Int ResourceCity::GetExtraAccumulationTerrainModifier(Int terrain) const noexcept {
    const auto values = live ? std::span<const Int>{live->terrain_modifiers} : terrain_modifiers;
    return terrain >= 0 && std::cmp_less(terrain, values.size()) ? values[terrain] : 0;
}

Int PlayerResources::Extraction(const ResourceCity& city, const ResourcePlot& plot) const {
    const Int id = plot.visible_resource;
    const auto& definition = *consumption_[id];
    Int rate = definition.base_rate;
    if ((plot.compatible_improvement && !plot.improvement_pillaged) || (plot.district && !plot.district_pillaged)) {
        rate = Add(rate, definition.improved_rate);
        rate = Add(rate, std::max(0, GetExtraAccumulationModifier(id)));
        rate = Add(rate, std::max(0, city.GetExtraAccumulationModifier()));
        const Int specific = !city.live && city.specific_modifiers.empty() ? plot.specific_bonus
            : city.GetExtraAccumulationSpecificResourceModifier(id);
        rate = Add(rate, std::max(0, specific));
        const Int diversity = city.GetExtraAccumulationForStrategicDiversityModifier();
        if (diversity > 0) {
            const auto* area = city.live && city.live->area ? &*city.live->area : city.area;
            for (Int type = 0; Valid(type); ++type) {
                if (!Accumulates(type)) continue;
                const bool local = area ? area->CountLocalResourceTypes(type, true) > 0
                    : std::cmp_less(type, city.local_counts.size()) && city.local_counts[type] > 0;
                if (local) rate = Add(rate, diversity);
            }
        }
    }

    Int percent = plot.terrain_percent;
    if (plot.terrain) {
        const auto [type, owner] = *plot.terrain;
        if (type == -1) return rate;
        percent = owner ? owner->GetExtraAccumulationTerrainModifier(type) : 1;
    }
    if (percent <= 0) return rate;
    const Int factor = ToQ8(Add(100, percent));
    const Int product = static_cast<Int>((Wide{ToQ8(rate)} * factor) >> 8);
    const Int scaled = product / 100;
    return (scaled >> 8) + ((scaled & 255) != 0);
}

// Linux XP2 RVA 0x2b6e310
void PlayerResources::IncrementAccumulatedResources(std::span<const ResourceCity> cities, const ResourceEffects& effects) {
    for (auto& account : accounts_) account.accumulated_q8 = 0;
    if (effects.begin_change_block) effects.begin_change_block();
    for (Int id = 0; Valid(id); ++id) {
        if (!Accumulates(id)) continue;
        (void)IsObsolete(id, effects);
        const Int imported = GetResourceImportedExtracted(id);
        if (imported > 0) ChangeResourceAmount(id, Kind::Owned, imported, effects);
        const Int free = GetFreeResourcesExtracted(id);
        if (free > 0) ChangeResourceAmount(id, Kind::Owned, free, effects);
    }

    Int last = -1;
    for (const auto& city : cities) {
        for (const auto& plot : city.purchased_plots) {
            const Int id = plot.visible_resource;
            if (!HasDefinition(id) || !consumption_[id]) continue;
            (void)IsObsolete(id, effects);
            if (!consumption_[id]->accumulate) continue;
            const Int delta = Extraction(city, plot);
            if (!delta) continue;
            ChangeResourceAmount(id, Kind::Owned, delta, effects);
            ChangeAccumulatedResourcesPerTurn(id, delta);
            last = id;
        }
    }
    if (effects.end_change_block) effects.end_change_block();
    if (last != -1 && effects.report_change) effects.report_change(last);
}

// Linux XP2 RVA 0x2b6e2d0
void PlayerResources::DoTurnActivate(std::span<const ResourceCity> cities, const ResourceEffects& effects) {
    IncrementAccumulatedResources(cities, effects);
    RefreshLuxuries(effects);
    if (effects.compute_park_amenities) effects.compute_park_amenities();
}

// Linux XP2 RVA 0x2b6eee0
void PlayerResources::PayResourceMaintenanceCosts(std::span<const BuildingResourceCost> costs,
                                                  const ResourceEffects& effects, const PowerNetwork* power) {
    for (const auto& row : costs) {
        if (!row.present || row.pillaged || row.maintenance <= 0 || !HasResource(row.resource, Kind::Owned)) continue;
        const Int paid = std::min(row.maintenance, GetResourceAmount(row.resource, Kind::Owned));
        ChangeResourceAmount(row.resource, Kind::Owned, -paid, effects);
        ChangeAccumulatedResourcesPerTurn(row.resource, -paid);
        if (effects.consume_for_building) effects.consume_for_building(row.resource, paid);
        else if (power) power->climate.ConsumeResource(power->owner, row.resource, paid, 0, power->major);
    }
}

// Linux XP2 RVA 0x2b70290
void PlayerResources::DoTurnDeactivate(const ResourceEffects& effects) {
    for (Int id = 0; Valid(id); ++id) {
        if (!Accumulates(id)) continue;
        const Int amount = GetResourceAmount(id, Kind::Owned);
        if (amount <= 0) continue;
        const Int cap = GetResourceStockpileCap(id);
        if (amount > cap) ChangeResourceAmount(id, Kind::Owned, Add(cap, -amount), effects);
    }
}

}  // namespace c6

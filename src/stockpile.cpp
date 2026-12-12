#include "c6/stockpile.hpp"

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

bool PlayerResources::Accumulates(Int id) const {
    return Valid(id) && consumption_[id] && consumption_[id]->accumulate;
}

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
        const Int available = GetAvailableResourceAmount(id);
        const Int cap = GetResourceStockpileCap(id);
        result[id] = cap > 0 ? std::min(available, cap) : available;
    }
    return result;
}

// Linux XP2 RVA 0x2b6d820
void PlayerResources::ChangeResourceAmount(Int id, Kind kind, Int delta, const ResourceEffects& effects) {
    if (!Valid(id) || !ValidKind(kind)) return;
    const bool accumulate = Accumulates(id);
    if (accumulate && kind != Kind::Owned) return;
    auto& amount = stock_[id].amounts[static_cast<Int>(kind)];
    amount = Add(amount, delta);
    if (accumulate) amount = std::max(0, amount);
    if (effects.allocate_luxuries) effects.allocate_luxuries();
    if (effects.amount_changed) effects.amount_changed(id, kind, delta);
    if (effects.report_change) effects.report_change(id);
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
    if (!Valid(id) || !consumption_[id]) return 0;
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

Int PlayerResources::Extraction(const ResourceCity& city, const ResourcePlot& plot) const {
    const Int id = plot.visible_resource;
    const auto& definition = *consumption_[id];
    Int rate = definition.base_rate;
    if ((plot.compatible_improvement && !plot.improvement_pillaged) || (plot.district && !plot.district_pillaged)) {
        rate = Add(rate, definition.improved_rate);
        rate = Add(rate, std::max(0, GetExtraAccumulationModifier(id)));
        rate = Add(rate, std::max(0, city.extra));
        rate = Add(rate, std::max(0, plot.specific_bonus));
        if (city.diversity_bonus > 0) {
            for (Int type = 0; Valid(type) && static_cast<std::size_t>(type) < city.local_counts.size(); ++type) {
                if (Accumulates(type) && city.local_counts[type] > 0) rate = Add(rate, city.diversity_bonus);
            }
        }
    }

    if (plot.terrain_percent <= 0) return rate;
    const Int factor = ToQ8(Add(100, plot.terrain_percent));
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
        const Int imported = GetResourceImportedExtracted(id);
        if (imported > 0) ChangeResourceAmount(id, Kind::Owned, imported, effects);
        const Int free = GetFreeResourcesExtracted(id);
        if (free > 0) ChangeResourceAmount(id, Kind::Owned, free, effects);
    }

    Int last = -1;
    for (const auto& city : cities) {
        for (const auto& plot : city.purchased_plots) {
            const Int id = plot.visible_resource;
            if (!Accumulates(id)) continue;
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
    if (effects.allocate_luxuries) effects.allocate_luxuries();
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

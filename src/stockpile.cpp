#include "c6/stockpile.hpp"
#include "c6/starting_grants.hpp"
#include "c6/builder.hpp"
#include "c6/envoy_orders.hpp"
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

// Linux XP2 RVA 0x23204c0
std::int32_t ResourceConsumption::GetDatabaseRowId() const noexcept { return database_row_id; }

// Linux XP2 RVA 0x226c670
void ResourceConsumption::SetDatabaseRowId(std::int32_t value) noexcept { database_row_id = value; }

// Linux XP2 RVA 0x22fdcf0
void ResourceConsumption::SetCollectionIndex(std::uint32_t value) noexcept { collection_index = value; }

// Linux XP2 RVA 0x20e0290
bool ResourceConsumption::IsAccumulate() const noexcept { return accumulate; }

// Linux XP2 RVA 0x226c680
void ResourceConsumption::SetIsAccumulate(bool value) noexcept { accumulate = value; }

// Linux XP2 RVA 0x2b74a60
std::int32_t ResourceConsumption::GetBaseExtractionRate() const noexcept { return base_rate; }

// Linux XP2 RVA 0x226c690
void ResourceConsumption::SetBaseExtractionRate(std::int32_t value) noexcept { base_rate = value; }

// Linux XP2 RVA 0x21d5f90
std::int32_t ResourceConsumption::GetImprovedExtractionRate() const noexcept { return improved_rate; }

// Linux XP2 RVA 0x226c6b0
void ResourceConsumption::SetImprovedExtractionRate(std::int32_t value) noexcept { improved_rate = value; }

// Linux XP2 RVA 0x2973ef0
std::int32_t ResourceConsumption::GetCO2perkWh() const noexcept { return co2_per_kwh; }

// Linux XP2 RVA 0x226c6a0
void ResourceConsumption::SetCO2perkWh(std::int32_t value) noexcept { co2_per_kwh = value; }

// Linux XP2 RVA 0x20ded40
std::int32_t ResourceConsumption::GetPowerProvided() const noexcept { return power_provided; }

// Linux XP2 RVA 0x226c6c0
void ResourceConsumption::SetPowerProvided(std::int32_t value) noexcept { power_provided = value; }

// Linux XP2 RVA 0x242c6d0
std::int32_t ResourceConsumption::GetStockpileCap() const noexcept { return stockpile_cap; }

// Linux XP2 RVA 0x226c6d0
void ResourceConsumption::SetStockpileCap(std::int32_t value) noexcept { stockpile_cap = value; }

// Linux XP2 RVA 0x21d6900
const ResourceDefinition* ResourceConsumption::GetResourceReference() const noexcept { return resource; }

// Linux XP2 RVA 0x23204e0
void ResourceConsumption::SetResourceReference(const ResourceDefinition* value) noexcept { resource = value; }

// Linux XP2 RVA 0x2320510
void ResourceConsumption::SetTechnologyReference(std::optional<std::int32_t> value) noexcept { obsolete_tech = value; }

// Linux XP2 RVA 0x2215a80
void ResourceConsumption::SetObsoleteTech(const char* value) {
    if (value) obsolete_tech_name = std::string(value);
    else obsolete_tech_name.reset();
}

// Linux XP2 RVA 0x231de60
const char* ResourceConsumption::GetTypeName() const noexcept { return type_name.c_str(); }

// Linux XP2 RVA 0x20e34b0
std::uint32_t ResourceConsumption::GetTypeHash() const noexcept { return type_hash; }

// Linux XP2 RVA 0x20ded50
std::uint32_t ResourceConsumption::GetResourceTypeHash() const noexcept { return type_hash; }

// Linux XP2 RVA 0x2215ae0
void ResourceConsumption::SetResourceType(const char* value) {
    type_name = value ? value : "";
    type_hash = value ? initialization::MakeHash(type_name.c_str()) : 0;
}

// Linux XP2 RVA 0x2b6bd70
PlayerResources::PlayerResources(const initialization::Player*) : economic_(100) {}

PlayerResources::PlayerResources(Economic economic, std::vector<std::optional<ResourceConsumption>> consumption,
                                 std::span<const ResourceDefinition> definitions)
    : PlayerResources(nullptr) {
    economic_ = economic;
    consumption_ = std::move(consumption);
    definitions_ = definitions;
    stock_.resize(consumption_.size());
    accounts_.resize(consumption_.size());
    if (!definitions.empty() && definitions.size() != consumption_.size())
        throw std::invalid_argument("resource definition and consumption counts differ");
    (void)economic_.AdjustForGameSpeed(0);
}

// Linux XP2 RVA 0x2b6c650
void PlayerResources::Initialize(initialization::Player& player, plot_yield::Player& viewer) {
    player_ = &player;
    viewer_ = &viewer;
    Reset();
    archive_id = 0x200000u | static_cast<std::uint16_t>(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b6b890
void PlayerResources::Reset() {
    if (viewer_) viewer_->unlocked.assign(consumption_.size(), false);
    extra_per_owned_luxury = extra_per_owned_bonus = 0;
    full_access_one_strategic_ = false;
    prevent_harvest_ = 0;
    stock_.assign(consumption_.size(), {});
    accounts_.assign(consumption_.size(), {});
    // Reset leaves the separate luxury allocation list intact.
}

// Linux XP2 RVA 0x2b6c640
void PlayerResources::Uninitialize() { archive_id = UINT32_MAX; }

// Linux XP2 RVA 0x2b74740
const initialization::Player& PlayerResources::GetPlayer() const {
    if (!player_) throw std::logic_error("missing resource owner");
    return *player_;
}

// Linux XP2 RVA 0x2b74b50
initialization::Player& PlayerResources::EditPlayer() {
    if (!player_) throw std::logic_error("missing resource owner");
    return *player_;
}

// Linux XP2 RVA 0x27e84a0
std::span<const CityResource> PlayerResources::GetCityResourceAllocation() const noexcept {
    return assignments_;
}

// Linux XP2 RVA 0x2b71320
Int PlayerResources::CalculateExcessLuxuries() const {
    Int total = 0;
    for (Int id = 0; std::cmp_less(id, definitions_.size()); ++id) {
        if (!HasDefinition(id) || definitions_[id].resource_class != ResourceClass::Luxury ||
            !CanAccessResourceForAmenities(id)) continue;
        const Int available = GetAvailableResourceAmount(id);
        if (available >= 2) total = Add(total, available - 1);
    }
    return std::max(total, 0);
}

bool PlayerResources::Valid(Int id) const noexcept {
    return id >= 0 && static_cast<std::size_t>(id) < accounts_.size();
}

bool PlayerResources::HasDefinition(Int id) const noexcept {
    return Valid(id) && (definitions_.empty() || definitions_[id].present);
}

bool PlayerResources::Accumulates(Int id) const {
    return HasDefinition(id) && consumption_[id] && consumption_[id]->IsAccumulate();
}

bool PlayerResources::HasPositiveStockpileCap(Int id) const {
    return HasDefinition(id) && consumption_[id] && consumption_[id]->GetStockpileCap() > 0;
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

// Linux XP2 RVA 0x2b6d290
std::vector<Int> PlayerResources::GetExportedResourceAmounts() const {
    std::vector<Int> result(accounts_.size());
    for (Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceAmount(id, Kind::Exported);
    return result;
}

// Linux XP2 RVA 0x2b6d340
std::vector<Int> PlayerResources::GetReservedResourceAmounts() const {
    std::vector<Int> result(accounts_.size());
    for (Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetReservedResourceAmount(id);
    return result;
}

// Linux XP2 RVA 0x2b6d3f0
std::vector<Int> PlayerResources::GetAccumulatedResourcesPerTurn() const {
    std::vector<Int> result(accounts_.size());
    for (Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceAccumulationPerTurn(id) >> 8;
    return result;
}

// Linux XP2 RVA 0x2b6d4b0
std::vector<Int> PlayerResources::GetImportedResourcesPerTurn() const {
    std::vector<Int> result(accounts_.size());
    for (Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceImportedExtracted(id);
    return result;
}

// Linux XP2 RVA 0x2b6dda0
std::vector<Int> PlayerResources::GetBonusResourcesPerTurn() const {
    std::vector<Int> result(accounts_.size());
    for (Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = Add(GetResourceImportedExtracted(id), GetFreeResourcesExtracted(id));
    return result;
}

// Linux XP2 RVA 0x2b71270
std::vector<Int> PlayerResources::GetResourceStockpileCaps() const {
    std::vector<Int> result(accounts_.size());
    for (Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceStockpileCap(id);
    return result;
}

// Linux XP2 RVA 0x2b6dbc0
std::vector<Int> PlayerResources::GetCityStateResourcesPerTurn(
        const initialization::Initializer& game, const influence::EnvoyOrders& envoys) const {
    std::vector<Int> result(accounts_.size());
    for (Int minor : game.GetAliveMinors()) {
        if (envoys.GetSuzerain(minor) != GetPlayer().GetID()) continue;
        for (Int id = 0; Valid(id); ++id) {
            if (!Accumulates(id)) continue;
            const auto* other = game.players.at(minor).GetResources();
            if (!other) throw std::logic_error("missing city-state resource account");
            const auto rate = other->GetResourceAccumulationPerTurn(id) >> 8;
            result[id] = Add(result[id], rate);
            if (envoys.GetCopyStrategicsCount(minor, GetPlayer().GetID()) > 0)
                result[id] = Add(result[id], rate);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2b6de60
void PlayerResources::GetResourcesExtractedByCity(const builder::World& world, std::span<const Int> purchased,
                                                  std::vector<ResourceSource>& out) const {
    const Int owner = GetPlayer().GetID();
    for (const auto index : purchased) {
        const auto* plot = world.yields.map.GetPlot(index);
        if (!plot) continue;
        const Int id = world.GetResourceExtractableAt(owner, plot);
        if (id == -1) continue;
        const auto& tile = world.yields.plots.at(index);
        ResourceSource source{id, 0, index, tile.pillaged};
        if (Accumulates(id)) {
            source.amount = consumption_[id]->GetBaseExtractionRate();
            if (tile.improvement != -1 && !tile.pillaged)
                source.amount = Add(source.amount, consumption_[id]->GetImprovedExtractionRate());
        } else if (HasDefinition(id)) source.amount = world.tiles.at(index).GetResourceCount();
        out.push_back(source);
    }
}

// Linux XP2 RVA 0x2b6e020
void PlayerResources::GetResourcesExtractedByCity(const builder::World& world, std::span<const Int> purchased,
                                                  std::vector<ResourceSourceSummary>& out) const {
    const Int owner = GetPlayer().GetID();
    for (const auto index : purchased) {
        const auto* plot = world.yields.map.GetPlot(index);
        if (!plot) continue;
        const Int id = world.GetResourceExtractableAt(owner, plot);
        if (id == -1) continue;
        const auto& tile = world.yields.plots.at(index);
        auto row = std::ranges::find(out, id, &ResourceSourceSummary::resource);
        Int amount = 0;
        if (Accumulates(id)) {
            amount = consumption_[id]->GetBaseExtractionRate();
            const bool improved = tile.improvement == -1
                ? tile.IsDistrictComplete() && !tile.IsDistrictPillaged() : !tile.pillaged;
            if (improved) amount = Add(amount, consumption_[id]->GetImprovedExtractionRate());
        } else if (HasDefinition(id)) amount = world.tiles.at(index).GetResourceCount();
        if (row == out.end()) out.push_back({id, amount, tile.pillaged});
        else {
            row->amount = Add(row->amount, amount);
            row->pillaged |= tile.pillaged;
        }
    }
}

// Linux XP2 RVA 0x2b6da50
void PlayerResources::ChangeExportResourceExtracted(Int id, Int delta) {
    if (Valid(id)) accounts_[id].exported = Add(accounts_[id].exported, delta);
}

// Linux XP2 RVA 0x2b6daa0
Int PlayerResources::GetResourceExportedExtracted(Int id) const {
    return Valid(id) ? accounts_[id].exported : 0;
}

// Linux XP2 RVA 0x2b6d5a0
Int PlayerResources::GetUnitResourceDemandPerTurn(Int id, const UnitActivation& units) const {
    return Valid(id) ? ToQ8(units.GetResourceDemandPerTurn(id)) : 0;
}

// Linux XP2 RVA 0x2b6d600
std::vector<Int> PlayerResources::GetUnitResourceDemandsPerTurn(const UnitActivation& units) const {
    std::vector<Int> result(accounts_.size());
    for (Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = units.GetResourceDemandPerTurn(id);
    return result;
}

// Linux XP2 RVA 0x2b6d720
std::vector<Int> PlayerResources::GetPowerResourceDemandsPerTurn() const {
    std::vector<Int> result(accounts_.size());
    for (Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetPowerResourceDemandPerTurn(id) >> 8;
    return result;
}

// Linux XP2 RVA 0x2b70060
void PlayerResources::CheckNotifications(const UnitActivation& units, const ResourceEffects& effects) const {
    for (Int id = 0; Valid(id); ++id) {
        if (!Accumulates(id)) continue;
        (void)IsObsolete(id, effects);
        const Int unit_demand = GetUnitResourceDemandPerTurn(id, units);
        const Int demand = Add(unit_demand, GetPowerResourceDemandPerTurn(id));
        if (GetResourceAccumulationPerTurn(id) < ToQ8(demand >> 8) && effects.advisor_negative_rate)
            effects.advisor_negative_rate(units.owner, id);
    }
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
    const Int adjusted = economic_.AdjustForGameSpeed(ToQ8(consumption_[id]->GetStockpileCap())) >> 8;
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
    Int rate = definition.GetBaseExtractionRate();
    if ((plot.compatible_improvement && !plot.improvement_pillaged) || (plot.district && !plot.district_pillaged)) {
        rate = Add(rate, definition.GetImprovedExtractionRate());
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
            if (!consumption_[id]->IsAccumulate()) continue;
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

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_Consumption
// XP2 pending 0x226c610
c6::ResourceConsumption::ResourceConsumption() {
    /* XP2 assembly
    0x226c610: push   r15
    0x226c612: push   r14
    0x226c614: push   rbx
    0x226c615: mov    rbx,rdi
    0x226c618: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c61d: mov    rax,QWORD PTR [rip+0x18ae814]        # 3b1ae38 <vtable for GameCore::Definition::Resource_Consumption+0xf3c90>
    0x226c624: add    rax,0x10
    0x226c628: mov    QWORD PTR [rbx],rax
    0x226c62b: lea    r14,[rbx+0x30]
    0x226c62f: mov    rdi,r14
    0x226c632: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c637: lea    rdi,[rbx+0x38]
    0x226c63b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226c640: pop    rbx
    0x226c641: pop    r14
    0x226c643: pop    r15
    0x226c645: ret
    0x226c646: mov    r15,rax
    0x226c649: mov    rdi,r14
    0x226c64c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226c651: jmp    226c656
    0x226c653: mov    r15,rax
    0x226c656: mov    rdi,rbx
    0x226c659: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226c65e: mov    rdi,r15
    0x226c661: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226c610";
}
// XP2 pending 0x227fdd0
c6::ResourceConsumption::~ResourceConsumption() {
    /* XP2 assembly
    0x227fdd0: push   rbx
    0x227fdd1: mov    rbx,rdi
    0x227fdd4: mov    rax,QWORD PTR [rip+0x189b05d]        # 3b1ae38 <vtable for GameCore::Definition::Resource_Consumption+0xf3c90>
    0x227fddb: add    rax,0x10
    0x227fddf: mov    QWORD PTR [rbx],rax
    0x227fde2: lea    rdi,[rbx+0x38]
    0x227fde6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fdeb: lea    rdi,[rbx+0x30]
    0x227fdef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fdf4: mov    rdi,rbx
    0x227fdf7: pop    rbx
    0x227fdf8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227fdd0";
}
// XP2 pending 0x227fe00
c6::ResourceConsumption::~ResourceConsumption() {
    /* XP2 assembly
    0x227fe00: push   rbx
    0x227fe01: mov    rbx,rdi
    0x227fe04: call   1f24470 <GameCore::Definition::Resource_Consumption::~Resource_Consumption()@plt>
    0x227fe09: mov    rdi,rbx
    0x227fe0c: pop    rbx
    0x227fe0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227fe00";
}
// XP2 pending 0x231de30
void c6::ResourceConsumption::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231de30: push   r14
    0x231de32: push   rbx
    0x231de33: push   rax
    0x231de34: mov    r14,rsi
    0x231de37: mov    rbx,rdi
    0x231de3a: call   1f6e080 <GameCore::Definition::Resource_Consumption::GetTypeName() const@plt>
    0x231de3f: mov    rdi,rbx
    0x231de42: mov    rsi,r14
    0x231de45: mov    rdx,rax
    0x231de48: add    rsp,0x8
    0x231de4c: pop    rbx
    0x231de4d: pop    r14
    0x231de4f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231de30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Resources
// XP2 pending 0x2b6c440
c6::PlayerResources::~PlayerResources() {
    /* XP2 assembly
    0x2b6c440: push   r14
    0x2b6c442: push   rbx
    0x2b6c443: push   rax
    0x2b6c444: mov    rbx,rdi
    0x2b6c447: call   1ee0d70 <GameCore::Player::Resources::Uninitialize()@plt>
    0x2b6c44c: lea    rdi,[rbx+0x368]
    0x2b6c453: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b6c458: lea    rdi,[rbx+0x338]
    0x2b6c45f: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c464: lea    rdi,[rbx+0x308]
    0x2b6c46b: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c470: lea    rdi,[rbx+0x2d8]
    0x2b6c477: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c47c: lea    rdi,[rbx+0x2a8]
    0x2b6c483: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c488: lea    rdi,[rbx+0x278]
    0x2b6c48f: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c494: lea    rdi,[rbx+0x250]
    0x2b6c49b: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4a0: lea    rdi,[rbx+0x228]
    0x2b6c4a7: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4ac: lea    rdi,[rbx+0x200]
    0x2b6c4b3: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4b8: lea    rdi,[rbx+0x1d8]
    0x2b6c4bf: call   1e83910 <FAutoVariable<Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4c4: lea    rdi,[rbx+0x1a8]
    0x2b6c4cb: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4d0: lea    rdi,[rbx+0x178]
    0x2b6c4d7: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4dc: lea    rdi,[rbx+0x148]
    0x2b6c4e3: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4e8: lea    rdi,[rbx+0x120]
    0x2b6c4ef: call   1f50e90 <FAutoVariable<Types::Vector<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4f4: lea    rdi,[rbx+0x108]
    0x2b6c4fb: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c500: lea    rdi,[rbx+0xf0]
    0x2b6c507: call   1e42630 <FAutoVariable<bool, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c50c: lea    rdi,[rbx+0xd8]
    0x2b6c513: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c518: lea    rdi,[rbx+0xc0]
    0x2b6c51f: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c524: lea    rdi,[rbx+0x98]
    0x2b6c52b: call   1f9c9e0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c530: mov    rdi,rbx
    0x2b6c533: add    rsp,0x8
    0x2b6c537: pop    rbx
    0x2b6c538: pop    r14
    0x2b6c53a: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b6c53f: mov    r14,rax
    0x2b6c542: lea    rdi,[rbx+0x368]
    0x2b6c549: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b6c54e: lea    rdi,[rbx+0x338]
    0x2b6c555: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c55a: lea    rdi,[rbx+0x308]
    0x2b6c561: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c566: lea    rdi,[rbx+0x2d8]
    0x2b6c56d: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c572: lea    rdi,[rbx+0x2a8]
    0x2b6c579: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c57e: lea    rdi,[rbx+0x278]
    0x2b6c585: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c58a: lea    rdi,[rbx+0x250]
    0x2b6c591: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c596: lea    rdi,[rbx+0x228]
    0x2b6c59d: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5a2: lea    rdi,[rbx+0x200]
    0x2b6c5a9: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5ae: lea    rdi,[rbx+0x1d8]
    0x2b6c5b5: call   1e83910 <FAutoVariable<Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5ba: lea    rdi,[rbx+0x1a8]
    0x2b6c5c1: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5c6: lea    rdi,[rbx+0x178]
    0x2b6c5cd: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5d2: lea    rdi,[rbx+0x148]
    0x2b6c5d9: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5de: lea    rdi,[rbx+0x120]
    0x2b6c5e5: call   1f50e90 <FAutoVariable<Types::Vector<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5ea: lea    rdi,[rbx+0x108]
    0x2b6c5f1: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5f6: lea    rdi,[rbx+0xf0]
    0x2b6c5fd: call   1e42630 <FAutoVariable<bool, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c602: lea    rdi,[rbx+0xd8]
    0x2b6c609: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c60e: lea    rdi,[rbx+0xc0]
    0x2b6c615: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c61a: lea    rdi,[rbx+0x98]
    0x2b6c621: call   1f9c9e0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c626: mov    rdi,rbx
    0x2b6c629: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b6c62e: mov    rdi,r14
    0x2b6c631: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2b6c440";
}
#endif // XP2 scaffold

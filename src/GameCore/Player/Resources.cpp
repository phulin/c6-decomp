#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/City/Founding.hpp"

#include "GameCore/City/Power.hpp"
#include "Simulation/Economic.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/RockBand.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace Simulation {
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

}

namespace GameCore::Definition {

// Linux XP2 RVA 0x23204c0
std::int32_t Resource_Consumption::GetDatabaseRowId() const noexcept { return database_row_id; }

// Linux XP2 RVA 0x226c670
void Resource_Consumption::SetDatabaseRowId(std::int32_t value) noexcept { database_row_id = value; }

// Linux XP2 RVA 0x22fdcf0
void Resource_Consumption::SetCollectionIndex(std::uint32_t value) noexcept { collection_index = value; }

// Linux XP2 RVA 0x20e0290
bool Resource_Consumption::IsAccumulate() const noexcept { return accumulate; }

// Linux XP2 RVA 0x226c680
void Resource_Consumption::SetIsAccumulate(bool value) noexcept { accumulate = value; }

// Linux XP2 RVA 0x2b74a60
std::int32_t Resource_Consumption::GetBaseExtractionRate() const noexcept { return base_rate; }

// Linux XP2 RVA 0x226c690
void Resource_Consumption::SetBaseExtractionRate(std::int32_t value) noexcept { base_rate = value; }

// Linux XP2 RVA 0x21d5f90
std::int32_t Resource_Consumption::GetImprovedExtractionRate() const noexcept { return improved_rate; }

// Linux XP2 RVA 0x226c6b0
void Resource_Consumption::SetImprovedExtractionRate(std::int32_t value) noexcept { improved_rate = value; }

// Linux XP2 RVA 0x2973ef0
std::int32_t Resource_Consumption::GetCO2perkWh() const noexcept { return co2_per_kwh; }

// Linux XP2 RVA 0x226c6a0
void Resource_Consumption::SetCO2perkWh(std::int32_t value) noexcept { co2_per_kwh = value; }

// Linux XP2 RVA 0x20ded40
std::int32_t Resource_Consumption::GetPowerProvided() const noexcept { return power_provided; }

// Linux XP2 RVA 0x226c6c0
void Resource_Consumption::SetPowerProvided(std::int32_t value) noexcept { power_provided = value; }

// Linux XP2 RVA 0x242c6d0
std::int32_t Resource_Consumption::GetStockpileCap() const noexcept { return stockpile_cap; }

// Linux XP2 RVA 0x226c6d0
void Resource_Consumption::SetStockpileCap(std::int32_t value) noexcept { stockpile_cap = value; }

// Linux XP2 RVA 0x21d6900
const Resource* Resource_Consumption::GetResourceReference() const noexcept { return resource; }

// Linux XP2 RVA 0x23204e0
void Resource_Consumption::SetResourceReference(const Resource* value) noexcept { resource = value; }

// Linux XP2 RVA 0x2320510
void Resource_Consumption::SetTechnologyReference(std::optional<std::int32_t> value) noexcept { obsolete_tech = value; }

// Linux XP2 RVA 0x2215a80
void Resource_Consumption::SetObsoleteTech(const char* value) {
    if (value) obsolete_tech_name = std::string(value);
    else obsolete_tech_name.reset();
}

// Linux XP2 RVA 0x231de60
const char* Resource_Consumption::GetTypeName() const noexcept { return type_name.c_str(); }

// Linux XP2 RVA 0x20e34b0
std::uint32_t Resource_Consumption::GetTypeHash() const noexcept { return type_hash; }

// Linux XP2 RVA 0x20ded50
std::uint32_t Resource_Consumption::GetResourceTypeHash() const noexcept { return type_hash; }

// Linux XP2 RVA 0x2215ae0
void Resource_Consumption::SetResourceType(const char* value) {
    type_name = value ? value : "";
    type_hash = value ? GameCore::Utilities::MakeHash(type_name.c_str()) : 0;
}

} // namespace GameCore::Definition

namespace GameCore::Player {

// Linux XP2 RVA 0x2b6bd70
Resources::Resources(const Instance*) : economic_(100) {}

Resources::Resources(Simulation::Economic economic, std::vector<std::optional<GameCore::Definition::Resource_Consumption>> consumption,
                                 std::span<const GameCore::Definition::Resource> definitions)
    : Resources(nullptr) {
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
void Resources::Initialize(Instance& player, Simulation::PlotYield::Player& viewer) {
    player_ = &player;
    viewer_ = &viewer;
    Reset();
    archive_id = 0x200000u | static_cast<std::uint16_t>(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b6b890
void Resources::Reset() {
    if (viewer_) viewer_->unlocked.assign(consumption_.size(), false);
    extra_per_owned_luxury = extra_per_owned_bonus = 0;
    full_access_one_strategic_ = false;
    prevent_harvest_ = 0;
    stock_.assign(consumption_.size(), {});
    accounts_.assign(consumption_.size(), {});
    // Reset leaves the separate luxury allocation list intact.
}

// Linux XP2 RVA 0x2b6c640
void Resources::Uninitialize() { archive_id = UINT32_MAX; }

// Linux XP2 RVA 0x2b74740
const Instance& Resources::GetPlayer() const {
    if (!player_) throw std::logic_error("missing resource owner");
    return *player_;
}

// Linux XP2 RVA 0x2b74b50
Instance& Resources::EditPlayer() {
    if (!player_) throw std::logic_error("missing resource owner");
    return *player_;
}

// Linux XP2 RVA 0x27e84a0
std::span<const Simulation::CityResource> Resources::GetCityResourceAllocation() const noexcept {
    return assignments_;
}

// Linux XP2 RVA 0x2b71320
Simulation::Int Resources::CalculateExcessLuxuries() const {
    Simulation::Int total = 0;
    for (Simulation::Int id = 0; std::cmp_less(id, definitions_.size()); ++id) {
        if (!HasDefinition(id) || definitions_[id].class_name != "RESOURCECLASS_LUXURY" ||
            !CanAccessResourceForAmenities(id)) continue;
        const Simulation::Int available = GetAvailableResourceAmount(id);
        if (available >= 2) total = Simulation::Add(total, available - 1);
    }
    return std::max(total, 0);
}

bool Resources::Valid(Simulation::Int id) const noexcept {
    return id >= 0 && static_cast<std::size_t>(id) < accounts_.size();
}

bool Resources::HasDefinition(Simulation::Int id) const noexcept {
    return Valid(id) && (definitions_.empty() || definitions_[id].present);
}

bool Resources::Accumulates(Simulation::Int id) const {
    return HasDefinition(id) && consumption_[id] && consumption_[id]->IsAccumulate();
}

bool Resources::HasPositiveStockpileCap(Simulation::Int id) const {
    return HasDefinition(id) && consumption_[id] && consumption_[id]->GetStockpileCap() > 0;
}

// Linux XP2 RVA 0x242c590
void Resources::ChangePreventHarvestResource(Simulation::Int delta) noexcept {
    prevent_harvest_ = Simulation::Add(prevent_harvest_, delta);
}

// Linux XP2 RVA 0x2bcd360
bool Resources::IsPreventHarvestResource() const noexcept { return prevent_harvest_ > 0; }

// Linux XP2 RVA 0x2b6cf70
Simulation::Int Resources::GetResourceAmount(Simulation::Int id, Simulation::Kind kind, bool subtract_reserved) const noexcept {
    if (!Valid(id) || !Simulation::ValidKind(kind)) return 0;
    const Simulation::Int amount = stock_[id].amounts[static_cast<Simulation::Int>(kind)];
    if (kind == Simulation::Kind::Owned && subtract_reserved)
        return Simulation::Add(amount, -std::max(0, GetReservedResourceAmount(id)));
    return amount;
}

// Linux XP2 RVA 0x2b6cf50
bool Resources::HasResource(Simulation::Int id, Simulation::Kind kind) const noexcept {
    return GetResourceAmount(id, kind) > 0;
}

// Linux XP2 RVA 0x2b6d030
Simulation::Int Resources::GetAvailableResourceAmount(Simulation::Int id, bool subtract_reserved) const noexcept {
    return Simulation::Add(GetResourceAmount(id, Simulation::Kind::Owned, subtract_reserved),
               GetResourceAmount(id, Simulation::Kind::Imported, subtract_reserved));
}

// Linux XP2 RVA 0x2b6d0f0
std::vector<Simulation::Int> Resources::GetAvailableResourceAmounts() const {
    std::vector<Simulation::Int> result(accounts_.size());
    for (Simulation::Int id = 0; Valid(id); ++id) {
        if (!HasDefinition(id)) continue;
        const Simulation::Int available = GetAvailableResourceAmount(id);
        const Simulation::Int cap = GetResourceStockpileCap(id);
        result[id] = cap > 0 ? std::min(available, cap) : available;
    }
    return result;
}

// Linux XP2 RVA 0x2b6d290
std::vector<Simulation::Int> Resources::GetExportedResourceAmounts() const {
    std::vector<Simulation::Int> result(accounts_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceAmount(id, Simulation::Kind::Exported);
    return result;
}

// Linux XP2 RVA 0x2b6d340
std::vector<Simulation::Int> Resources::GetReservedResourceAmounts() const {
    std::vector<Simulation::Int> result(accounts_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetReservedResourceAmount(id);
    return result;
}

// Linux XP2 RVA 0x2b6d3f0
std::vector<Simulation::Int> Resources::GetAccumulatedResourcesPerTurn() const {
    std::vector<Simulation::Int> result(accounts_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceAccumulationPerTurn(id) >> 8;
    return result;
}

// Linux XP2 RVA 0x2b6d4b0
std::vector<Simulation::Int> Resources::GetImportedResourcesPerTurn() const {
    std::vector<Simulation::Int> result(accounts_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceImportedExtracted(id);
    return result;
}

// Linux XP2 RVA 0x2b6dda0
std::vector<Simulation::Int> Resources::GetBonusResourcesPerTurn() const {
    std::vector<Simulation::Int> result(accounts_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = Simulation::Add(GetResourceImportedExtracted(id), GetFreeResourcesExtracted(id));
    return result;
}

// Linux XP2 RVA 0x2b71270
std::vector<Simulation::Int> Resources::GetResourceStockpileCaps() const {
    std::vector<Simulation::Int> result(accounts_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceStockpileCap(id);
    return result;
}

// Linux XP2 RVA 0x2b6dbc0
std::vector<Simulation::Int> Resources::GetCityStateResourcesPerTurn(
        const Simulation::Initialization::Initializer& game, const Simulation::Influence::EnvoyOrders& envoys) const {
    std::vector<Simulation::Int> result(accounts_.size());
    for (Simulation::Int minor : game.GetAliveMinors()) {
        if (envoys.GetSuzerain(minor) != GetPlayer().GetID()) continue;
        for (Simulation::Int id = 0; Valid(id); ++id) {
            if (!Accumulates(id)) continue;
            const auto* other = game.players.at(minor).GetResources();
            if (!other) throw std::logic_error("missing city-state resource account");
            const auto rate = other->GetResourceAccumulationPerTurn(id) >> 8;
            result[id] = Simulation::Add(result[id], rate);
            if (envoys.GetCopyStrategicsCount(minor, GetPlayer().GetID()) > 0)
                result[id] = Simulation::Add(result[id], rate);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2b6de60
void Resources::GetResourcesExtractedByCity(const GameCore::Map::Improvement::Builder& world, std::span<const Simulation::Int> purchased,
                                                  std::vector<Simulation::ResourceSource>& out) const {
    const Simulation::Int owner = GetPlayer().GetID();
    for (const auto index : purchased) {
        const auto* plot = world.yields.map.GetPlot(index);
        if (!plot) continue;
        const Simulation::Int id = world.GetResourceExtractableAt(owner, plot);
        if (id == -1) continue;
        const auto& tile = world.yields.plots.at(index);
        Simulation::ResourceSource source{id, 0, index, tile.pillaged};
        if (Accumulates(id)) {
            source.amount = consumption_[id]->GetBaseExtractionRate();
            if (tile.improvement != -1 && !tile.pillaged)
                source.amount = Simulation::Add(source.amount, consumption_[id]->GetImprovedExtractionRate());
        } else if (HasDefinition(id)) source.amount = world.tiles.at(index).GetResourceCount();
        out.push_back(source);
    }
}

// Linux XP2 RVA 0x2b6e020
void Resources::GetResourcesExtractedByCity(const GameCore::Map::Improvement::Builder& world, std::span<const Simulation::Int> purchased,
                                                  std::vector<Simulation::ResourceSourceSummary>& out) const {
    const Simulation::Int owner = GetPlayer().GetID();
    for (const auto index : purchased) {
        const auto* plot = world.yields.map.GetPlot(index);
        if (!plot) continue;
        const Simulation::Int id = world.GetResourceExtractableAt(owner, plot);
        if (id == -1) continue;
        const auto& tile = world.yields.plots.at(index);
        auto row = std::ranges::find(out, id, &Simulation::ResourceSourceSummary::resource);
        Simulation::Int amount = 0;
        if (Accumulates(id)) {
            amount = consumption_[id]->GetBaseExtractionRate();
            const bool improved = tile.improvement == -1
                ? tile.IsDistrictComplete() && !tile.IsDistrictPillaged() : !tile.pillaged;
            if (improved) amount = Simulation::Add(amount, consumption_[id]->GetImprovedExtractionRate());
        } else if (HasDefinition(id)) amount = world.tiles.at(index).GetResourceCount();
        if (row == out.end()) out.push_back({id, amount, tile.pillaged});
        else {
            row->amount = Simulation::Add(row->amount, amount);
            row->pillaged |= tile.pillaged;
        }
    }
}

// Linux XP2 RVA 0x2b6da50
void Resources::ChangeExportResourceExtracted(Simulation::Int id, Simulation::Int delta) {
    if (Valid(id)) accounts_[id].exported = Simulation::Add(accounts_[id].exported, delta);
}

// Linux XP2 RVA 0x2b6daa0
Simulation::Int Resources::GetResourceExportedExtracted(Simulation::Int id) const {
    return Valid(id) ? accounts_[id].exported : 0;
}

// Linux XP2 RVA 0x2b6d5a0
Simulation::Int Resources::GetUnitResourceDemandPerTurn(Simulation::Int id, const Simulation::UnitActivation& units) const {
    return Valid(id) ? Simulation::ToQ8(units.GetResourceDemandPerTurn(id)) : 0;
}

// Linux XP2 RVA 0x2b6d600
std::vector<Simulation::Int> Resources::GetUnitResourceDemandsPerTurn(const Simulation::UnitActivation& units) const {
    std::vector<Simulation::Int> result(accounts_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = units.GetResourceDemandPerTurn(id);
    return result;
}

// Linux XP2 RVA 0x2b6d720
std::vector<Simulation::Int> Resources::GetPowerResourceDemandsPerTurn() const {
    std::vector<Simulation::Int> result(accounts_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetPowerResourceDemandPerTurn(id) >> 8;
    return result;
}

// Linux XP2 RVA 0x2b70060
void Resources::CheckNotifications(const Simulation::UnitActivation& units, const Simulation::ResourceEffects& effects) const {
    for (Simulation::Int id = 0; Valid(id); ++id) {
        if (!Accumulates(id)) continue;
        (void)IsObsolete(id);
        const Simulation::Int unit_demand = GetUnitResourceDemandPerTurn(id, units);
        const Simulation::Int demand = Simulation::Add(unit_demand, GetPowerResourceDemandPerTurn(id));
        if (GetResourceAccumulationPerTurn(id) < Simulation::ToQ8(demand >> 8) && effects.advisor_negative_rate)
            effects.advisor_negative_rate(units.owner, id);
    }
}

// Linux XP2 RVA 0x2b6d820
void Resources::ChangeResourceAmount(Simulation::Int id, Simulation::Kind kind, Simulation::Int delta, const Simulation::ResourceEffects& effects) {
    if (!Simulation::ValidKind(kind) || !HasDefinition(id)) return;
    const bool accumulate = Accumulates(id);
    if (accumulate && kind != Simulation::Kind::Owned) return;
    auto& amount = stock_[id].amounts[static_cast<Simulation::Int>(kind)];
    amount = Simulation::Add(amount, delta);
    if (accumulate) amount = std::max(0, amount);
    if (effects.game_present) {
        if (!effects.uninitializing) RefreshLuxuries(effects);
        if (effects.amount_changed) effects.amount_changed(id, kind, delta);
    }
    if (effects.report_change) effects.report_change(id);
}

// Linux XP2 RVA 0x2b6da40
void Resources::ChangeFreeResources(Simulation::Int id, Simulation::Int delta, const Simulation::ResourceEffects& effects) {
    ChangeResourceAmount(id, Simulation::Kind::Owned, delta, effects);
}

// Linux XP2 RVA 0x2b6cff0
Simulation::Int Resources::GetReservedResourceAmount(Simulation::Int id) const noexcept {
    return Valid(id) ? stock_[id].reserved : 0;
}

// Linux XP2 RVA 0x2b710b0
void Resources::ChangeReservedResourceAmount(Simulation::Int id, Simulation::Int delta) {
    if (Valid(id)) stock_[id].reserved = std::max(0, Simulation::Add(stock_[id].reserved, delta));
}

// Linux XP2 RVA 0x2b6d200
Simulation::Int Resources::GetResourceStockpileCap(Simulation::Int id) const {
    if (!HasDefinition(id) || !consumption_[id]) return 0;
    const Simulation::Int adjusted = Simulation::AdjustWholeForGameSpeed(economic_, consumption_[id]->GetStockpileCap());
    return Simulation::Add(adjusted, accounts_[id].cap_modifier);
}

// Linux XP2 RVA 0x2b71210
void Resources::ChangeResourceStockpileCapModifier(Simulation::Int id, Simulation::Int delta) {
    if (!HasDefinition(id)) return;
    const Simulation::Int adjusted = Simulation::AdjustWholeForGameSpeed(economic_, delta);
    accounts_[id].cap_modifier = Simulation::Add(accounts_[id].cap_modifier, adjusted);
}

// Linux XP2 RVA 0x2b70450
Simulation::Int Resources::GetExtraAccumulationModifier(Simulation::Int id) const {
    return Valid(id) ? accounts_[id].extra : 0;
}

// Linux XP2 RVA 0x2b711e0
void Resources::ChangeExtraAccumulationModifier(Simulation::Int id, Simulation::Int delta) {
    if (Valid(id)) accounts_[id].extra = Simulation::Add(accounts_[id].extra, delta);
}

// Linux XP2 RVA 0x2b6d560
Simulation::Int Resources::GetResourceImportedExtracted(Simulation::Int id) const {
    return Valid(id) ? accounts_[id].imported : 0;
}

// Linux XP2 RVA 0x2b6dae0
void Resources::ChangeImportResourceExtracted(Simulation::Int id, Simulation::Int delta) {
    if (id == -1) return;
    if (player_ && Context::Globals::GetContext() && Context::Globals::GetDefinitions())
        id = Definitions::GetResourceDefinitions().FindIndex(unsigned(id));
    if (Valid(id)) accounts_[id].imported = Simulation::Add(accounts_[id].imported, delta);
}

// Linux XP2 RVA 0x2b6db80
Simulation::Int Resources::GetFreeResourcesExtracted(Simulation::Int id) const {
    return Valid(id) ? accounts_[id].free : 0;
}

// Linux XP2 RVA 0x2b6db30
void Resources::ChangeFreeResourcesExtracted(Simulation::Int id, Simulation::Int delta) {
    if (id == -1) return;
    if (player_ && Context::Globals::GetContext() && Context::Globals::GetDefinitions())
        id = Definitions::GetResourceDefinitions().FindIndex(unsigned(id));
    if (Valid(id)) accounts_[id].free = Simulation::Add(accounts_[id].free, delta);
}

// Linux XP2 RVA 0x20a12c0
Simulation::Int Resources::GetResourceAccumulationPerTurn(Simulation::Int id) const {
    return Valid(id) ? accounts_[id].accumulated_q8 : 0;
}

// Linux XP2 RVA 0x2b6d090
void Resources::ChangeAccumulatedResourcesPerTurn(Simulation::Int id, Simulation::Int delta) {
    if (Valid(id)) accounts_[id].accumulated_q8 = Simulation::Add(accounts_[id].accumulated_q8, Simulation::ToQ8(delta));
}

} // namespace GameCore::Player

namespace GameCore::Definition {

// Linux XP2 RVA 0x2b74d60
std::optional<Simulation::Int> Resource_Consumption::GetTechnologyReference() const noexcept {
    return obsolete_tech;
}

} // namespace GameCore::Definition

namespace GameCore::Player {

// Linux XP2 RVA 0x2b70200
bool Resources::IsObsolete(Simulation::Int id) const {
    if (!HasDefinition(id) || !consumption_[id]) return false;
    const auto tech = consumption_[id]->GetTechnologyReference();
    if (tech && player_ && player_->game && player_->game->graphs) {
        if (const auto* research = player_->GetTechs())
            (void)research->HasTech(player_->game->graphs->techs, *tech);
    }
    // XP2 clears the result even after calling HasTech.
    return false;
}

} // namespace GameCore::Player

namespace Simulation {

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

}

namespace GameCore::Player {

Simulation::Int Resources::Extraction(const Simulation::ResourceCity& city, const Simulation::ResourcePlot& plot) const {
    const Simulation::Int id = plot.visible_resource;
    const auto& definition = *consumption_[id];
    Simulation::Int rate = definition.GetBaseExtractionRate();
    if ((plot.compatible_improvement && !plot.improvement_pillaged) || (plot.district && !plot.district_pillaged)) {
        rate = Simulation::Add(rate, definition.GetImprovedExtractionRate());
        rate = Simulation::Add(rate, std::max(0, GetExtraAccumulationModifier(id)));
        rate = Simulation::Add(rate, std::max(0, city.GetExtraAccumulationModifier()));
        const Simulation::Int specific = !city.live && city.specific_modifiers.empty() ? plot.specific_bonus
            : city.GetExtraAccumulationSpecificResourceModifier(id);
        rate = Simulation::Add(rate, std::max(0, specific));
        const Simulation::Int diversity = city.GetExtraAccumulationForStrategicDiversityModifier();
        if (diversity > 0) {
            const auto* area = city.live && city.live->area ? &*city.live->area : city.area;
            for (Simulation::Int type = 0; Valid(type); ++type) {
                if (!Accumulates(type)) continue;
                const bool local = area ? area->CountLocalResourceTypes(type, true) > 0
                    : std::cmp_less(type, city.local_counts.size()) && city.local_counts[type] > 0;
                if (local) rate = Simulation::Add(rate, diversity);
            }
        }
    }

    Simulation::Int percent = plot.terrain_percent;
    if (plot.terrain) {
        const auto [type, owner] = *plot.terrain;
        if (type == -1) return rate;
        percent = owner ? owner->GetExtraAccumulationTerrainModifier(type) : 1;
    }
    if (percent <= 0) return rate;
    const Simulation::Int factor = Simulation::ToQ8(Simulation::Add(100, percent));
    const Simulation::Int product = static_cast<Simulation::Int>((Simulation::Wide{Simulation::ToQ8(rate)} * factor) >> 8);
    const Simulation::Int scaled = product / 100;
    return (scaled >> 8) + ((scaled & 255) != 0);
}

// Linux XP2 RVA 0x2b6e310
void Resources::IncrementAccumulatedResources(std::span<const Simulation::ResourceCity> cities, const Simulation::ResourceEffects& effects) {
    for (auto& account : accounts_) account.accumulated_q8 = 0;
    if (effects.begin_change_block) effects.begin_change_block();
    for (Simulation::Int id = 0; Valid(id); ++id) {
        if (!Accumulates(id)) continue;
        (void)IsObsolete(id);
        const Simulation::Int imported = GetResourceImportedExtracted(id);
        if (imported > 0) ChangeResourceAmount(id, Simulation::Kind::Owned, imported, effects);
        const Simulation::Int free = GetFreeResourcesExtracted(id);
        if (free > 0) ChangeResourceAmount(id, Simulation::Kind::Owned, free, effects);
    }

    Simulation::Int last = -1;
    for (const auto& city : cities) {
        for (const auto& plot : city.purchased_plots) {
            const Simulation::Int id = plot.visible_resource;
            if (!HasDefinition(id) || !consumption_[id]) continue;
            (void)IsObsolete(id);
            if (!consumption_[id]->IsAccumulate()) continue;
            const Simulation::Int delta = Extraction(city, plot);
            if (!delta) continue;
            ChangeResourceAmount(id, Simulation::Kind::Owned, delta, effects);
            ChangeAccumulatedResourcesPerTurn(id, delta);
            last = id;
        }
    }
    if (effects.end_change_block) effects.end_change_block();
    if (last != -1 && effects.report_change) effects.report_change(last);
}

// Linux XP2 RVA 0x2b6e2d0
void Resources::DoTurnActivate(std::span<const Simulation::ResourceCity> cities, const Simulation::ResourceEffects& effects) {
    IncrementAccumulatedResources(cities, effects);
    RefreshLuxuries(effects);
    auto* game = player_ ? GetPlayer().game : nullptr;
    auto* parks = game && game->components ? Game::NationalParks::Edit(*game->components) : nullptr;
    if (parks) parks->ComputeParkAmenitiesForPlayer(GetPlayer().GetID());
    else if (effects.compute_park_amenities) effects.compute_park_amenities();
}

// Linux XP2 RVA 0x2b6eee0
void Resources::PayResourceMaintenanceCosts(std::span<const Simulation::BuildingResourceCost> costs,
                                                  const Simulation::ResourceEffects& effects, const Simulation::PowerNetwork* power) {
    for (const auto& row : costs) {
        if (!row.present || row.pillaged || row.maintenance <= 0 || !HasResource(row.resource, Simulation::Kind::Owned)) continue;
        const Simulation::Int paid = std::min(row.maintenance, GetResourceAmount(row.resource, Simulation::Kind::Owned));
        ChangeResourceAmount(row.resource, Simulation::Kind::Owned, -paid, effects);
        ChangeAccumulatedResourcesPerTurn(row.resource, -paid);
        if (effects.consume_for_building) effects.consume_for_building(row.resource, paid);
        else if (power) power->climate.ConsumeResource(power->owner, row.resource, paid, 0, power->major);
    }
}

// Linux XP2 RVA 0x2b70290
void Resources::DoTurnDeactivate(const Simulation::ResourceEffects& effects) {
    for (Simulation::Int id = 0; Valid(id); ++id) {
        if (!Accumulates(id)) continue;
        const Simulation::Int amount = GetResourceAmount(id, Simulation::Kind::Owned);
        if (amount <= 0) continue;
        const Simulation::Int cap = GetResourceStockpileCap(id);
        if (amount > cap) ChangeResourceAmount(id, Simulation::Kind::Owned, Simulation::Add(cap, -amount), effects);
    }
}

} // namespace GameCore::Player

namespace GameCore::Definition {

// XP2 pending 0x226c610
void Resource_Consumption::Construct() {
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
    ::xp2::unimplemented(0x226c610);
}

// XP2 pending 0x227fdd0
// XP2 pending 0x227fe00
void Resource_Consumption::Destruct() {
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
    /* XP2 assembly
    0x227fe00: push   rbx
    0x227fe01: mov    rbx,rdi
    0x227fe04: call   1f24470 <GameCore::Definition::Resource_Consumption::~Resource_Consumption()@plt>
    0x227fe09: mov    rdi,rbx
    0x227fe0c: pop    rbx
    0x227fe0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227fdd0);
}

// Linux XP2 RVA 0x231de30
void Resource_Consumption::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

} // namespace GameCore::Definition

namespace GameCore::Player {

// XP2 pending 0x2b6c440
void Resources::Destruct() {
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
    ::xp2::unimplemented(0x2b6c440);
}

std::span<Simulation::ResourceStock> Resources::Stock() noexcept { return stock_; }

std::span<const Simulation::ResourceStock> Resources::Stock() const noexcept { return stock_; }

std::span<const Simulation::CityResource> Resources::Assignments() const noexcept { return GetCityResourceAllocation(); }

} // namespace GameCore::Player

#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"

#include "GameCore/City/Power.hpp"
#include "Simulation/Economic.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/RockBand.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace Simulation {

ResourceStockView& ResourceStockView::operator=(const ResourceStock& row) {
    amounts = row.amounts;
    reserved = row.reserved;
    bans = row.bans;
    no_cap = row.no_cap;
    return *this;
}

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
void Resource_Consumption::SetTechnologyReference(const Technology* value) noexcept {
    technology = value;
    obsolete_tech = value ? std::optional{static_cast<std::int32_t>(value->GetCollectionIndex())} : std::nullopt;
}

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
Resources::Resources(const Instance*, Simulation::ArchiveSync* sync)
    : economic_(100), m_syncArchive(*this, "Player::Resources", sync) {
    m_syncArchive.Register("m_aFreeResourceVisibility", visibility_.get());
    m_syncArchive.Register("m_iExtraAmenitiesPerOwnedLuxuryResource", &extra_per_owned_luxury);
    m_syncArchive.Register("m_iExtraAmenitiesPerOwnedBonusResource", &extra_per_owned_bonus);
    m_syncArchive.Register("m_bFullAccessOneStrategic", &full_access_one_strategic_);
    m_syncArchive.Register("m_iPreventHarvestResource", &prevent_harvest_);
    m_syncArchive.Register("m_aResourceOwnership", &ownership_);
    m_syncArchive.Register("m_aAccumulatedResourcePerTurn", &accumulated_);
    m_syncArchive.Register("m_aUnitResourceDemandPerTurn", &unit_demand_);
    m_syncArchive.Register("m_aPowerResourceDemandPerTurn", &power_demand_);
    m_syncArchive.Register("m_aLuxuryAllocations", &assignments_);
    m_syncArchive.Register("m_aiReservedResources", &reserved_);
    m_syncArchive.Register("m_aiBannedResources", &bans_);
    m_syncArchive.Register("m_aiNoCapResources", &no_cap_);
    m_syncArchive.Register("m_iExportResourceExtracted", &exported_);
    m_syncArchive.Register("m_iImportResourceExtracted", &imported_);
    m_syncArchive.Register("m_iFreeResourcesExtracted", &free_);
    m_syncArchive.Register("m_aiExtraAccumulationModifier", &extra_);
    m_syncArchive.Register("m_aiResourceStockpileCapModifier", &cap_modifier_);
}

void Resources::BindStock() {
    stock_.clear();
    stock_.reserve(ownership_.size());
    for (unsigned i = 0; i < ownership_.size(); ++i)
        stock_.push_back({{ownership_[i].data()}, reserved_[i], bans_[i], no_cap_[i]});
}

// Replacing a scenario account keeps registrations local to the receiver.
Resources& Resources::operator=(Resources&& rhs) {
    if (this == &rhs) return *this;
    economic_ = rhs.economic_;
    consumption_ = std::move(rhs.consumption_);
    definitions_ = rhs.definitions_;
    player_ = rhs.player_;
    *visibility_ = std::move(*rhs.visibility_);
    extra_per_owned_luxury = std::move(rhs.extra_per_owned_luxury);
    extra_per_owned_bonus = std::move(rhs.extra_per_owned_bonus);
    full_access_one_strategic_ = std::move(rhs.full_access_one_strategic_);
    prevent_harvest_ = std::move(rhs.prevent_harvest_);
    ownership_ = std::move(rhs.ownership_);
    accumulated_ = std::move(rhs.accumulated_);
    unit_demand_ = std::move(rhs.unit_demand_);
    power_demand_ = std::move(rhs.power_demand_);
    assignments_ = std::move(rhs.assignments_);
    reserved_ = std::move(rhs.reserved_);
    bans_ = std::move(rhs.bans_);
    no_cap_ = std::move(rhs.no_cap_);
    exported_ = std::move(rhs.exported_);
    imported_ = std::move(rhs.imported_);
    free_ = std::move(rhs.free_);
    extra_ = std::move(rhs.extra_);
    cap_modifier_ = std::move(rhs.cap_modifier_);
    rhs.stock_.clear();
    BindStock();
    archive_id = rhs.archive_id;
    m_syncArchive.SetID(archive_id);
    return *this;
}

Resources::Resources(Simulation::Economic economic, std::vector<std::optional<GameCore::Definition::Resource_Consumption>> consumption,
                                 std::span<const GameCore::Definition::Resource> definitions, Simulation::ArchiveSync* sync)
    : Resources(nullptr, sync) {
    economic_ = economic;
    consumption_ = std::move(consumption);
    definitions_ = definitions;
    Reset();
    if (!definitions.empty() && definitions.size() != consumption_.size())
        throw std::invalid_argument("resource definition and consumption counts differ");
    (void)economic_.AdjustForGameSpeed(0);
}

// Linux XP2 RVA 0x2b6c650
void Resources::Initialize(Instance& player, Simulation::PlotYield::Player& viewer) {
    player_ = &player;
    viewer.unlocked.Bind(visibility_);
    Reset();
    archive_id = ComponentID{PlayerTypes(GetPlayer().GetID()), 0, ComponentID::PLAYER_RESOURCES}.GetBits();
    m_syncArchive.SetID(archive_id);
}

// Linux XP2 RVA 0x2b6b890
void Resources::Reset() {
    if (consumption_.size() > UINT32_MAX) throw std::length_error("resource definition count");
    const auto count = static_cast<unsigned>(consumption_.size());
    visibility_->assign(count, false);
    extra_per_owned_luxury = extra_per_owned_bonus = 0;
    full_access_one_strategic_ = false;
    prevent_harvest_ = 0;
    ownership_.resize(count);
    for (auto& amounts : ownership_) amounts.assign(3, 0);
    for (auto* rates : {&accumulated_, &unit_demand_, &power_demand_}) rates->values.assign(count, {});
    for (auto* values : {&reserved_, &bans_, &no_cap_}) values->assign(count, 0);
    for (auto* values : {&exported_, &imported_, &free_, &extra_, &cap_modifier_}) values->assign(count, 0);
    BindStock();
    // Reset leaves the separate luxury allocation list intact.
}

// Linux XP2 RVA 0x2b6c640
void Resources::Uninitialize() {
    archive_id = UINT32_MAX;
    m_syncArchive.SetID(archive_id);
}

// Linux XP2 RVA 0x2b74740
const Instance& Resources::GetPlayer() const {
    if (player_.IsNULL()) throw std::logic_error("missing resource owner");
    return *player_;
}

// Linux XP2 RVA 0x2b74b50
Instance& Resources::EditPlayer() {
    if (player_.IsNULL()) throw std::logic_error("missing resource owner");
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
    return id >= 0 && static_cast<std::size_t>(id) < ownership_.size();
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
    const Simulation::Int amount = ownership_[id][static_cast<Simulation::Int>(kind)];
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
    std::vector<Simulation::Int> result(ownership_.size());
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
    std::vector<Simulation::Int> result(ownership_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceAmount(id, Simulation::Kind::Exported);
    return result;
}

// Linux XP2 RVA 0x2b6d340
std::vector<Simulation::Int> Resources::GetReservedResourceAmounts() const {
    std::vector<Simulation::Int> result(ownership_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetReservedResourceAmount(id);
    return result;
}

// Linux XP2 RVA 0x2b6d3f0
std::vector<Simulation::Int> Resources::GetAccumulatedResourcesPerTurn() const {
    std::vector<Simulation::Int> result(ownership_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceAccumulationPerTurn(id) >> 8;
    return result;
}

// Linux XP2 RVA 0x2b6d4b0
std::vector<Simulation::Int> Resources::GetImportedResourcesPerTurn() const {
    std::vector<Simulation::Int> result(ownership_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceImportedExtracted(id);
    return result;
}

// Linux XP2 RVA 0x2b6dda0
std::vector<Simulation::Int> Resources::GetBonusResourcesPerTurn() const {
    std::vector<Simulation::Int> result(ownership_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = Simulation::Add(GetResourceImportedExtracted(id), GetFreeResourcesExtracted(id));
    return result;
}

// Linux XP2 RVA 0x2b71270
std::vector<Simulation::Int> Resources::GetResourceStockpileCaps() const {
    std::vector<Simulation::Int> result(ownership_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = GetResourceStockpileCap(id);
    return result;
}

// Linux XP2 RVA 0x2b6dbc0
std::vector<Simulation::Int> Resources::GetCityStateResourcesPerTurn(
        const Simulation::Initialization::Initializer& game, const Simulation::Influence::EnvoyOrders& envoys) const {
    std::vector<Simulation::Int> result(ownership_.size());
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
                                                  std::vector<ResourceSource>& out) const {
    const Simulation::Int owner = GetPlayer().GetID();
    for (const auto index : purchased) {
        const auto* plot = world.yields.map.GetPlot(index);
        if (!plot) continue;
        const Simulation::Int id = world.GetResourceExtractableAt(owner, plot);
        if (id == -1) continue;
        const auto& tile = world.yields.plots.at(index);
        ResourceSource source;
        source.m_eResource = ResourceTypes(id);
        source.m_uiPlotIndex = static_cast<unsigned int>(index);
        source.m_bPillaged = tile.pillaged;
        if (Accumulates(id)) {
            source.m_iResourceAmount = consumption_[id]->GetBaseExtractionRate();
            if (tile.improvement != -1 && !tile.pillaged)
                source.m_iResourceAmount = Simulation::Add(source.m_iResourceAmount, consumption_[id]->GetImprovedExtractionRate());
        } else if (HasDefinition(id)) source.m_iResourceAmount = world.tiles.at(index).GetResourceCount();
        out.push_back(source);
    }
}

// Linux XP2 RVA 0x2b6e020
void Resources::GetResourcesExtractedByCity(const GameCore::Map::Improvement::Builder& world, std::span<const Simulation::Int> purchased,
                                                  std::vector<ResourceSourceSummary>& out) const {
    const Simulation::Int owner = GetPlayer().GetID();
    for (const auto index : purchased) {
        const auto* plot = world.yields.map.GetPlot(index);
        if (!plot) continue;
        const Simulation::Int id = world.GetResourceExtractableAt(owner, plot);
        if (id == -1) continue;
        const auto& tile = world.yields.plots.at(index);
        const ResourceTypes resource{id};
        // Linux XP2 RVA 0x2b71440
        const auto matches = [&resource](const ResourceSourceSummary& entry) {
            return entry.m_eResource == resource;
        };
        auto row = std::find_if(out.begin(), out.end(), matches);
        Simulation::Int amount = 0;
        if (Accumulates(id)) {
            amount = consumption_[id]->GetBaseExtractionRate();
            const bool improved = tile.improvement == -1
                ? tile.IsDistrictComplete() && !tile.IsDistrictPillaged() : !tile.pillaged;
            if (improved) amount = Simulation::Add(amount, consumption_[id]->GetImprovedExtractionRate());
        } else if (HasDefinition(id)) amount = world.tiles.at(index).GetResourceCount();
        if (row == out.end()) {
            auto& entry = out.emplace_back();
            entry.m_eResource = resource;
            entry.m_iResourceAmount = amount;
            entry.m_bAnyPillaged = tile.pillaged;
        } else {
            row->m_iResourceAmount = Simulation::Add(row->m_iResourceAmount, amount);
            row->m_bAnyPillaged |= tile.pillaged;
        }
    }
}

// Linux XP2 RVA 0x2b6da50
void Resources::ChangeExportResourceExtracted(Simulation::Int id, Simulation::Int delta) {
    if (Valid(id)) exported_[id] = Simulation::Add(exported_[id], delta);
}

// Linux XP2 RVA 0x2b6daa0
Simulation::Int Resources::GetResourceExportedExtracted(Simulation::Int id) const {
    return Valid(id) ? exported_[id] : 0;
}

// Linux XP2 RVA 0x2b6d5a0
Simulation::Int Resources::GetUnitResourceDemandPerTurn(Simulation::Int id, const Simulation::UnitActivation& units) const {
    return Valid(id) ? Simulation::ToQ8(units.GetResourceDemandPerTurn(id)) : 0;
}

// Linux XP2 RVA 0x2b6d600
std::vector<Simulation::Int> Resources::GetUnitResourceDemandsPerTurn(const Simulation::UnitActivation& units) const {
    std::vector<Simulation::Int> result(ownership_.size());
    for (Simulation::Int id = 0; Valid(id); ++id)
        if (HasDefinition(id)) result[id] = units.GetResourceDemandPerTurn(id);
    return result;
}

// Linux XP2 RVA 0x2b6d720
std::vector<Simulation::Int> Resources::GetPowerResourceDemandsPerTurn() const {
    std::vector<Simulation::Int> result(ownership_.size());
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
    auto& amount = ownership_[id][static_cast<Simulation::Int>(kind)];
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
    return Valid(id) ? reserved_[id] : 0;
}

// Linux XP2 RVA 0x2b710b0
void Resources::ChangeReservedResourceAmount(Simulation::Int id, Simulation::Int delta) {
    if (Valid(id)) reserved_[id] = std::max(0, Simulation::Add(reserved_[id], delta));
}

// Linux XP2 RVA 0x2b6d200
Simulation::Int Resources::GetResourceStockpileCap(Simulation::Int id) const {
    if (!HasDefinition(id) || !consumption_[id]) return 0;
    const Simulation::Int adjusted = Simulation::AdjustWholeForGameSpeed(economic_, consumption_[id]->GetStockpileCap());
    return Simulation::Add(adjusted, cap_modifier_[id]);
}

// Linux XP2 RVA 0x2b71210
void Resources::ChangeResourceStockpileCapModifier(Simulation::Int id, Simulation::Int delta) {
    if (!HasDefinition(id)) return;
    const Simulation::Int adjusted = Simulation::AdjustWholeForGameSpeed(economic_, delta);
    cap_modifier_[id] = Simulation::Add(cap_modifier_[id], adjusted);
}

// Linux XP2 RVA 0x2b70450
Simulation::Int Resources::GetExtraAccumulationModifier(Simulation::Int id) const {
    return Valid(id) ? extra_[id] : 0;
}

// Linux XP2 RVA 0x2b711e0
void Resources::ChangeExtraAccumulationModifier(Simulation::Int id, Simulation::Int delta) {
    if (Valid(id)) extra_[id] = Simulation::Add(extra_[id], delta);
}

// Linux XP2 RVA 0x2b6d560
Simulation::Int Resources::GetResourceImportedExtracted(Simulation::Int id) const {
    return Valid(id) ? imported_[id] : 0;
}

// Linux XP2 RVA 0x2b6dae0
void Resources::ChangeImportResourceExtracted(Simulation::Int id, Simulation::Int delta) {
    if (id == -1) return;
    if (!player_.IsNULL() && Context::Globals::GetContext() && Context::Globals::GetDefinitions())
        id = Definitions::GetResourceDefinitions().FindIndex(unsigned(id));
    if (Valid(id)) imported_[id] = Simulation::Add(imported_[id], delta);
}

// Linux XP2 RVA 0x2b6db80
Simulation::Int Resources::GetFreeResourcesExtracted(Simulation::Int id) const {
    return Valid(id) ? free_[id] : 0;
}

// Linux XP2 RVA 0x2b6db30
void Resources::ChangeFreeResourcesExtracted(Simulation::Int id, Simulation::Int delta) {
    if (id == -1) return;
    if (!player_.IsNULL() && Context::Globals::GetContext() && Context::Globals::GetDefinitions())
        id = Definitions::GetResourceDefinitions().FindIndex(unsigned(id));
    if (Valid(id)) free_[id] = Simulation::Add(free_[id], delta);
}

// Linux XP2 RVA 0x20a12c0
Simulation::Int Resources::GetResourceAccumulationPerTurn(Simulation::Int id) const {
    return Valid(id) ? accumulated_[id].raw : 0;
}

// Linux XP2 RVA 0x2b6d090
void Resources::ChangeAccumulatedResourcesPerTurn(Simulation::Int id, Simulation::Int delta) {
    if (Valid(id)) accumulated_[id].raw = Simulation::Add(accumulated_[id].raw, Simulation::ToQ8(delta));
}

} // namespace GameCore::Player

namespace GameCore::Definition {

// Linux XP2 RVA 0x2b74d60
const Technology* Resource_Consumption::GetTechnologyReference() const noexcept {
    return technology;
}

} // namespace GameCore::Definition

namespace GameCore::Player {

// Linux XP2 RVA 0x2b70200
bool Resources::IsObsolete(Simulation::Int id) const {
    if (!HasDefinition(id) || !consumption_[id]) return false;
    const auto* reference = consumption_[id]->GetTechnologyReference();
    const auto tech = reference ? std::optional{static_cast<Simulation::Int>(reference->GetCollectionIndex())}
                                : consumption_[id]->obsolete_tech;
    if (tech && !player_.IsNULL() && player_->game && player_->game->graphs) {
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
    for (auto& value : accumulated_) value.raw = 0;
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
    auto* game = !player_.IsNULL() ? GetPlayer().game : nullptr;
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

// Linux XP2 RVA 0x226c610
Resource_Consumption::Resource_Consumption() = default;

Resource_Consumption::Resource_Consumption(bool accumulate, std::int32_t base, std::int32_t improved, std::int32_t cap,
                         std::optional<std::int32_t> obsolete)
    : accumulate(accumulate), base_rate(base), improved_rate(improved), stockpile_cap(cap), obsolete_tech(obsolete) {}

// Linux XP2 RVA 0x227fdd0
// Linux XP2 RVA 0x227fe00
Resource_Consumption::~Resource_Consumption() = default;

// Linux XP2 RVA 0x231de30
void Resource_Consumption::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition

namespace GameCore::Player {

// Linux XP2 RVA 0x2b6c440
Resources::~Resources() { Uninitialize(); }

std::span<Simulation::ResourceStockView> Resources::Stock() noexcept { return stock_; }

std::span<const Simulation::ResourceStockView> Resources::Stock() const noexcept { return stock_; }

std::span<const Simulation::CityResource> Resources::Assignments() const noexcept { return GetCityResourceAllocation(); }

} // namespace GameCore::Player

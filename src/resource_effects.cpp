#include "c6/resource_effects.hpp"

#include "c6/builder.hpp"
#include "c6/resource_reveal.hpp"
#include "c6/deals.hpp"
#include "c6/found_city.hpp"
#include "c6/player_effects.hpp"

#include <stdexcept>

namespace c6::found_city {
namespace {

Id add(Id a, Id b) { return Id(Hash(a) + Hash(b)); }

std::size_t yield_count(const CityResources& resources) {
    if (!resources.rates) return 0;
    const auto& yields = resources.rates->rules.defs.yields;
    return yields.empty() ? 6 : yields.size();
}

} // namespace

void BindResourcePlots(Record& record, std::span<const Plot> plots) {
    auto& resources = record.EditResources();
    // The native constructor already had the definition tables. Complete the
    // deferred allocation here without clearing changes made since construction.
    resources.area.reset();
    if (auto& rates = record.yields) {
        const auto& rules = rates->rules;
        resources.by_count.values.resize(yield_count(resources));
        resources.by_type.values.resize(yield_count(resources));
        resources.terrain_modifiers.resize(rules.defs.terrains.size());
        resources.specific_modifiers.resize(rules.defs.resources.size());
        rates->resources = &resources;
        if (!plots.empty()) resources.area.emplace(record, rules, plots);
    }
    record.trade.resources = resources.area ? &resources : nullptr;
    record.growth.amenities.area = resources.area ? &*resources.area : nullptr;
}

// Linux XP2 RVA 0x24222e0
CityResources& Record::EditResources() { MarkEdited(&resources); return resources; }

// Linux XP2 RVA 0x28c65d0
void CityResources::Initialize(Record& record, std::span<const Plot> plots) {
    parent = &record;
    harvest_bonus = 0;
    const auto yields = yield_count(*this);
    by_count = {std::vector<Id>(yields)};
    by_type = {std::vector<Id>(yields)};
    extra = diversity_bonus = 0;
    record.growth.amenities.extra_per_local_luxury = 0;
    terrain_modifiers.assign(rates ? rates->rules.defs.terrains.size() : 0, 0);
    specific_modifiers.assign(rates ? rates->rules.defs.resources.size() : 0, 0);
    BindResourcePlots(record, plots);
}

// Linux XP2 RVA 0x28c6da0
const Record& CityResources::GetCity() const {
    if (!parent) throw std::logic_error("city resources have no parent");
    return *parent;
}

// Linux XP2 RVA 0x28c6780
Id CityResources::CountLocalResources(Hash resource_class) const {
    const auto& record = GetCity();
    const auto& tiles = area.value();
    const auto& rules = tiles.rules;
    Id count = 0;
    for (Hash i = 0; i < CityHexspace::GetNumPlots(); ++i) {
        const auto* plot = CityHexspace::GetPlotFromCityIndex(rules.map, record, i);
        if (!plot) continue;
        const auto* working = tiles.GetWorkingCity(plot->location);
        if (!working || working->key.id != record.GetID()) continue;
        const auto type = rules.GetVisibleResource(record.GetOwner(), tiles.GetResourceType(rules.plots.at(plot->index)));
        if (type == -1) continue;
        switch (resource_class) {
        case 0xa3fcd07b: // Bonus
        case 0xa9f06a65: // Luxury
        case 0xc163880a: // Strategic
        case plot_yield::artifact_class:
            if (tiles.GetResourceClassTypeHash(rules.defs.resources.at(type)) == resource_class) ++count;
            break;
        }
    }
    return count;
}

// Linux XP2 RVA 0x24222f0
void CityResources::ChangeResourceYieldByCount(Id yield, Id delta) {
    by_count[yield] = add(by_count[yield], delta);
}

// Linux XP2 RVA 0x2423340
void CityResources::ChangeYieldByNumberOfResources(Id yield, Id delta) {
    by_type[yield] = add(by_type[yield], delta);
}

// Linux XP2 RVA 0x28c6fb0
Id CityResources::GetResourceYieldByCount(Id yield) const { return by_count[yield]; }

// Linux XP2 RVA 0x28c6fc0
Id CityResources::GetYieldByNumberOfResources(Id yield) const { return by_type[yield]; }

// Linux XP2 RVA 0x2be5980
Id CityResources::GetHarvestBonusModifier() const { return harvest_bonus; }

// Linux XP2 RVA 0x24286c0
void CityResources::ChangeHarvestBonusModifier(Id delta) {
    harvest_bonus = add(harvest_bonus, delta);
}

// Linux XP2 RVA 0x242b280
void CityResources::ChangeExtraAccumulationModifier(Id delta) {
    extra = add(extra, delta);
}

// Linux XP2 RVA 0x242b2a0
void CityResources::ChangeExtraAccumulationForStrategicDiversityModifier(Id delta) {
    diversity_bonus = add(diversity_bonus, delta);
}

// Linux XP2 RVA 0x242b2c0
void CityResources::ChangeExtraAccumulationSpecificResourceModifier(Id resource, Id delta) {
    auto& value = specific_modifiers.at(resource);
    value = add(value, delta);
}

// Linux XP2 RVA 0x242b6d0
void CityResources::ChangeExtraAccumulationTerrainModifier(Id terrain, Id delta) {
    auto& value = terrain_modifiers.at(terrain);
    value = add(value, delta);
}

} // namespace c6::found_city

namespace c6::resource_effects {
namespace {

Id negate(Id amount) { return Id(0u - std::uint32_t(amount)); }

void change_accumulation(PlayerResources& player, Id resource, Id delta) {
    if (resource != -1) {
        player.ChangeExtraAccumulationModifier(resource, delta);
        return;
    }
    for (Id i = 0; i < std::ssize(player.Stock()); ++i) {
        if (player.Accumulates(i)) player.ChangeExtraAccumulationModifier(i, delta);
    }
}

bool change_cap(PlayerResources& player, Id resource, Id delta, const ResourceEffects& effects) {
    if (!delta) return false;
    if (resource == -1) {
        for (Id i = 0; i < std::ssize(player.Stock()); ++i) {
            if (player.HasPositiveStockpileCap(i)) player.ChangeResourceStockpileCapModifier(i, delta);
        }
    } else {
        if (!player.HasPositiveStockpileCap(resource)) return true;
        player.ChangeResourceStockpileCapModifier(resource, delta);
    }
    if (effects.report_change) effects.report_change(resource);
    return true;
}

} // namespace

using player_effects::AsInt;

namespace {
void grant_resource(builder::Player& player, Id resource, Id amount) {
    if (!player.stock) throw std::logic_error("missing grant resource account");
    player.stock->ChangeFreeResources(resource, amount, player.effects);
}
} // namespace

// Linux XP2 RVA 0x236acc0
bool GrantFreeResourceFromUnitPlot::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x236ad40
bool GrantFreeResourceFromUnitPlot::Apply(const initialization::StartingUnit& unit, builder::World& world) const {
    const auto& rules = world.yields;
    const Id owner = unit.GetOwner();
    const auto* plot = unit.GetPlot(rules.map);
    if (plot) {
        const Id type = rules.GetVisibleResource(owner, GrowthPlots::GetResourceType(rules.plots.at(plot->index)));
        if (type != -1) grant_resource(world.players.at(owner), type, amount);
    }
    return false;
}

// Linux XP2 RVA 0x236adc0
bool GrantFreeResourceFromUnitPlot::Remove() const { return false; }

// Linux XP2 RVA 0x236add0
bool GrantFreeResourceFromUnitPlot::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236ae00
bool GrantFreeResourceInCity::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x236aec0
bool GrantFreeResourceInCity::Apply(const Record& city, builder::World& world) const {
    grant_resource(world.players.at(city.GetOwner()), resource, amount);
    return true;
}

// Linux XP2 RVA 0x236aef0
bool GrantFreeResourceInCity::Remove(const Record& city, builder::World& world) const {
    grant_resource(world.players.at(city.GetOwner()), resource, negate(amount));
    return true;
}

// Linux XP2 RVA 0x236af40
bool GrantFreeResourceVisibility::Initialize(const Arguments& args) {
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x236afb0
bool GrantFreeResourceVisibility::Apply(resource_reveal::Resources& player) const {
    player.SetFreeResourceVisibility(resource);
    return false;
}

// Linux XP2 RVA 0x236afd0
bool GrantFreeResourceVisibility::Remove() const { return false; }

// Linux XP2 RVA 0x236afe0
bool GrantFreeResourceVisibility::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a39c0
bool AdjustCityResourceHarvestBonus::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a3a40
bool AdjustCityResourceHarvestBonus::Apply(Record& city) const {
    city.EditResources().ChangeHarvestBonusModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a3a60
bool AdjustCityResourceHarvestBonus::Remove(Record& city) const {
    city.EditResources().ChangeHarvestBonusModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ce710
bool AdjustCityExtraAccumulate::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23ce790
bool AdjustCityExtraAccumulate::Apply(Record& city) const {
    city.EditResources().ChangeExtraAccumulationModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23ce7b0
bool AdjustCityExtraAccumulate::Remove(Record& city) const {
    city.EditResources().ChangeExtraAccumulationModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ce7f0
bool AdjustCityExtraAccumulateForStrategicDiversity::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23ce870
bool AdjustCityExtraAccumulateForStrategicDiversity::Apply(Record& city) const {
    city.EditResources().ChangeExtraAccumulationForStrategicDiversityModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23ce890
bool AdjustCityExtraAccumulateForStrategicDiversity::Remove(Record& city) const {
    city.EditResources().ChangeExtraAccumulationForStrategicDiversityModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ce8d0
bool AdjustCityExtraAccumulateSpecificResource::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23ce990
bool AdjustCityExtraAccumulateSpecificResource::Apply(Record& city) const {
    city.EditResources().ChangeExtraAccumulationSpecificResourceModifier(resource, amount);
    return true;
}

// Linux XP2 RVA 0x23ce9b0
bool AdjustCityExtraAccumulateSpecificResource::Remove(Record& city) const {
    city.EditResources().ChangeExtraAccumulationSpecificResourceModifier(resource, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ce9f0
bool AdjustCityExtraAmenityForLuxuryDiversity::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23cea70
bool AdjustCityExtraAmenityForLuxuryDiversity::Apply(Record& city) const {
    city.growth.amenities.ChangeExtraAmenityModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cea90
bool AdjustCityExtraAmenityForLuxuryDiversity::Remove(Record& city) const {
    city.growth.amenities.ChangeExtraAmenityModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d01e0
bool AdjustExtraAccumaltionTerrainModifier::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    terrain = args.terrain_type;
    return true;
}

// Linux XP2 RVA 0x23d02a0
bool AdjustExtraAccumaltionTerrainModifier::Apply(Record& city) const {
    city.EditResources().ChangeExtraAccumulationTerrainModifier(terrain, amount);
    return true;
}

// Linux XP2 RVA 0x23d02c0
bool AdjustExtraAccumaltionTerrainModifier::Remove(Record& city) const {
    city.EditResources().ChangeExtraAccumulationTerrainModifier(terrain, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d4160
bool AdjustPlayerPreventHarvestResource::Initialize(const Arguments& args) {
    enabled = args.enable;
    return true;
}

// Linux XP2 RVA 0x23d41c0
bool AdjustPlayerPreventHarvestResource::Apply(PlayerResources& player) const {
    player.ChangePreventHarvestResource(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d41f0
bool AdjustPlayerPreventHarvestResource::Remove(PlayerResources& player) const {
    player.ChangePreventHarvestResource(enabled ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d43a0
bool AdjustPlayerResourceAccumulationModifier::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23d4460
bool AdjustPlayerResourceAccumulationModifier::Apply(PlayerResources& player) const {
    change_accumulation(player, resource, amount);
    return true;
}

// Linux XP2 RVA 0x23d4540
bool AdjustPlayerResourceAccumulationModifier::Remove(PlayerResources& player) const {
    change_accumulation(player, resource, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d4640
bool AdjustPlayerResourceStockpileCap::Initialize(const Arguments& args) {
    resource = args.resource_type;
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d4700
bool AdjustPlayerResourceStockpileCap::Apply(PlayerResources& player, const ResourceEffects& effects) const {
    return change_cap(player, resource, amount, effects);
}

// Linux XP2 RVA 0x23d4890
bool AdjustPlayerResourceStockpileCap::Remove(PlayerResources& player, const ResourceEffects& effects) const {
    return change_cap(player, resource, negate(amount), effects);
}

// Linux XP2 RVA 0x23d3a50
bool AdjustPlayerFreeResourceImportExtraction::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23d3b10
bool AdjustPlayerFreeResourceImportExtraction::Apply(PlayerResources& player) const {
    player.ChangeImportResourceExtracted(resource, amount);
    return true;
}

// Linux XP2 RVA 0x23d3b30
bool AdjustPlayerFreeResourceImportExtraction::Remove(PlayerResources& player) const {
    player.ChangeImportResourceExtracted(resource, negate(amount));
    return true;
}

// Linux XP2 RVA 0x234e8a0
bool AdjustPlayerFreeResourceImport::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x234e960
bool AdjustPlayerFreeResourceImport::Apply(deals::Player& player) const {
    player.BeginImportResource(resource, amount);
    return true;
}

// Linux XP2 RVA 0x234e980
bool AdjustPlayerFreeResourceImport::Remove(deals::Player& player) const {
    player.EndImportResource(resource, amount);
    return true;
}

// Linux XP2 RVA 0x23d2b20
bool AdjustPlayerBanResource::Initialize(const Arguments& args) {
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23d2b90
bool AdjustPlayerBanResource::Apply(PlayerResources& player) const {
    player.ChangeBannedResource(resource, 1);
    return true;
}

// Linux XP2 RVA 0x23d2bb0
bool AdjustPlayerBanResource::Remove(PlayerResources& player) const {
    player.ChangeBannedResource(resource, -1);
    return true;
}

// Linux XP2 RVA 0x23d3e40
bool AdjustPlayerNoCapResource::Initialize(const Arguments& args) {
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23d3eb0
bool AdjustPlayerNoCapResource::Apply(PlayerResources& player) const {
    player.ChangeNoCapResource(resource, 1);
    return true;
}

// Linux XP2 RVA 0x23d3ed0
bool AdjustPlayerNoCapResource::Remove(PlayerResources& player) const {
    player.ChangeNoCapResource(resource, -1);
    return true;
}

// Linux XP2 RVA 0x234e9d0
bool AdjustPlayerFullAccessOneStrategic::Initialize(const Arguments& args) {
    access = args.access;
    return true;
}

// Linux XP2 RVA 0x234ea30
bool AdjustPlayerFullAccessOneStrategic::Apply(PlayerResources& player) const {
    player.SetFullAccessOneStrategic(access);
    return true;
}

// Linux XP2 RVA 0x234ea50
bool AdjustPlayerFullAccessOneStrategic::Remove(PlayerResources& player) const {
    player.SetFullAccessOneStrategic(!access);
    return true;
}

// Linux XP2 RVA 0x234f800
bool AdjustPlayerOwnedBonusResourceAmenities::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234f880
bool AdjustPlayerOwnedBonusResourceAmenities::Apply(PlayerResources& player, const ResourceEffects& effects) const {
    player.ChangeExtraAmenitiesPerOwnedBonusResource(amount, effects);
    return true;
}

// Linux XP2 RVA 0x234f8a0
bool AdjustPlayerOwnedBonusResourceAmenities::Remove(PlayerResources& player, const ResourceEffects& effects) const {
    player.ChangeExtraAmenitiesPerOwnedBonusResource(negate(amount), effects);
    return true;
}

// Linux XP2 RVA 0x234f8e0
bool AdjustPlayerOwnedLuxuryAmenities::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234f960
bool AdjustPlayerOwnedLuxuryAmenities::Apply(PlayerResources& player, const ResourceEffects& effects) const {
    player.ChangeExtraAmenitiesPerOwnedLuxuryResource(amount, effects);
    return true;
}

// Linux XP2 RVA 0x234f980
bool AdjustPlayerOwnedLuxuryAmenities::Remove(PlayerResources& player, const ResourceEffects& effects) const {
    player.ChangeExtraAmenitiesPerOwnedLuxuryResource(negate(amount), effects);
    return true;
}

namespace {
void change_free_extraction(PlayerResources& player, Id resource, Id delta) {
    if (resource != -1) {
        player.ChangeFreeResourcesExtracted(resource, delta);
        return;
    }
    // The native all-resources path passes the type hash to a setter that
    // resolves it back to the resource index. Stock is indexed already.
    for (Id i = 0; i < std::ssize(player.Stock()); ++i) {
        if (player.Accumulates(i)) player.ChangeFreeResourcesExtracted(i, delta);
    }
}
} // namespace

// Linux XP2 RVA 0x23dcf10
bool GrantPlayerFreeResourceExtracted::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23dcfd0
bool GrantPlayerFreeResourceExtracted::Apply(PlayerResources& player) const {
    change_free_extraction(player, resource, amount);
    return true;
}

// Linux XP2 RVA 0x23dd0a0
bool GrantPlayerFreeResourceExtracted::Remove(PlayerResources& player) const {
    change_free_extraction(player, resource, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23dcb70
bool GrantFreeResourceExtracted::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23dcc30
bool GrantFreeResourceExtracted::Apply(const Record& city, const Resolve& resolve) const {
    change_free_extraction(resolve(city.GetOwner()), resource, amount);
    return true;
}

// Linux XP2 RVA 0x23dcd10
bool GrantFreeResourceExtracted::Remove(const Record& city, const Resolve& resolve) const {
    change_free_extraction(resolve(city.GetOwner()), resource, negate(amount));
    return true;
}

} // namespace c6::resource_effects

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAccumulate
// XP2 pending 0x24375b0
c6::resource_effects::AdjustCityExtraAccumulate::~AdjustCityExtraAccumulate() {
    throw "TODO: reconstruct 0x24375b0";
}
// XP2 pending 0x25e94c0
c6::resource_effects::AdjustCityExtraAccumulate::AdjustCityExtraAccumulate() {
    throw "TODO: reconstruct 0x25e94c0";
}
// XP2 pending 0x23ce6f0
const char * c6::resource_effects::AdjustCityExtraAccumulate::GetTypeName() {
    throw "TODO: reconstruct 0x23ce6f0";
}
// XP2 pending 0x23ce700
void c6::resource_effects::AdjustCityExtraAccumulate::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ce700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity
// XP2 pending 0x24375d0
c6::resource_effects::AdjustCityExtraAccumulateForStrategicDiversity::~AdjustCityExtraAccumulateForStrategicDiversity() {
    throw "TODO: reconstruct 0x24375d0";
}
// XP2 pending 0x25e9a20
c6::resource_effects::AdjustCityExtraAccumulateForStrategicDiversity::AdjustCityExtraAccumulateForStrategicDiversity() {
    throw "TODO: reconstruct 0x25e9a20";
}
// XP2 pending 0x23ce7d0
const char * c6::resource_effects::AdjustCityExtraAccumulateForStrategicDiversity::GetTypeName() {
    throw "TODO: reconstruct 0x23ce7d0";
}
// XP2 pending 0x23ce7e0
void c6::resource_effects::AdjustCityExtraAccumulateForStrategicDiversity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ce7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource
// XP2 pending 0x24375f0
c6::resource_effects::AdjustCityExtraAccumulateSpecificResource::~AdjustCityExtraAccumulateSpecificResource() {
    throw "TODO: reconstruct 0x24375f0";
}
// XP2 pending 0x25e9f80
c6::resource_effects::AdjustCityExtraAccumulateSpecificResource::AdjustCityExtraAccumulateSpecificResource() {
    throw "TODO: reconstruct 0x25e9f80";
}
// XP2 pending 0x23ce8b0
const char * c6::resource_effects::AdjustCityExtraAccumulateSpecificResource::GetTypeName() {
    throw "TODO: reconstruct 0x23ce8b0";
}
// XP2 pending 0x23ce8c0
void c6::resource_effects::AdjustCityExtraAccumulateSpecificResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ce8c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity
// XP2 pending 0x2437610
c6::resource_effects::AdjustCityExtraAmenityForLuxuryDiversity::~AdjustCityExtraAmenityForLuxuryDiversity() {
    throw "TODO: reconstruct 0x2437610";
}
// XP2 pending 0x25ea4e0
c6::resource_effects::AdjustCityExtraAmenityForLuxuryDiversity::AdjustCityExtraAmenityForLuxuryDiversity() {
    throw "TODO: reconstruct 0x25ea4e0";
}
// XP2 pending 0x23ce9d0
const char * c6::resource_effects::AdjustCityExtraAmenityForLuxuryDiversity::GetTypeName() {
    throw "TODO: reconstruct 0x23ce9d0";
}
// XP2 pending 0x23ce9e0
void c6::resource_effects::AdjustCityExtraAmenityForLuxuryDiversity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ce9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityResourceHarvestBonus
// XP2 pending 0x2435c30
c6::resource_effects::AdjustCityResourceHarvestBonus::~AdjustCityResourceHarvestBonus() {
    throw "TODO: reconstruct 0x2435c30";
}
// XP2 pending 0x257ddb0
c6::resource_effects::AdjustCityResourceHarvestBonus::AdjustCityResourceHarvestBonus() {
    throw "TODO: reconstruct 0x257ddb0";
}
// XP2 pending 0x23a39a0
const char * c6::resource_effects::AdjustCityResourceHarvestBonus::GetTypeName() {
    throw "TODO: reconstruct 0x23a39a0";
}
// XP2 pending 0x23a39b0
void c6::resource_effects::AdjustCityResourceHarvestBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a39b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier
// XP2 pending 0x24378d0
c6::resource_effects::AdjustExtraAccumaltionTerrainModifier::~AdjustExtraAccumaltionTerrainModifier() {
    throw "TODO: reconstruct 0x24378d0";
}
// XP2 pending 0x25f1ae0
c6::resource_effects::AdjustExtraAccumaltionTerrainModifier::AdjustExtraAccumaltionTerrainModifier() {
    throw "TODO: reconstruct 0x25f1ae0";
}
// XP2 pending 0x23d01c0
const char * c6::resource_effects::AdjustExtraAccumaltionTerrainModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23d01c0";
}
// XP2 pending 0x23d01d0
void c6::resource_effects::AdjustExtraAccumaltionTerrainModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d01d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanResource
// XP2 pending 0x2437cc0
c6::resource_effects::AdjustPlayerBanResource::~AdjustPlayerBanResource() {
    throw "TODO: reconstruct 0x2437cc0";
}
// XP2 pending 0x25fbef0
c6::resource_effects::AdjustPlayerBanResource::AdjustPlayerBanResource() {
    throw "TODO: reconstruct 0x25fbef0";
}
// XP2 pending 0x23d2b00
const char * c6::resource_effects::AdjustPlayerBanResource::GetTypeName() {
    throw "TODO: reconstruct 0x23d2b00";
}
// XP2 pending 0x23d2b10
void c6::resource_effects::AdjustPlayerBanResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d2b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeResourceImport
// XP2 pending 0x24320a0
c6::resource_effects::AdjustPlayerFreeResourceImport::~AdjustPlayerFreeResourceImport() {
    throw "TODO: reconstruct 0x24320a0";
}
// XP2 pending 0x2495700
c6::resource_effects::AdjustPlayerFreeResourceImport::AdjustPlayerFreeResourceImport() {
    throw "TODO: reconstruct 0x2495700";
}
// XP2 pending 0x234e880
const char * c6::resource_effects::AdjustPlayerFreeResourceImport::GetTypeName() {
    throw "TODO: reconstruct 0x234e880";
}
// XP2 pending 0x234e890
void c6::resource_effects::AdjustPlayerFreeResourceImport::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234e890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction
// XP2 pending 0x2437e40
c6::resource_effects::AdjustPlayerFreeResourceImportExtraction::~AdjustPlayerFreeResourceImportExtraction() {
    throw "TODO: reconstruct 0x2437e40";
}
// XP2 pending 0x25ffad0
c6::resource_effects::AdjustPlayerFreeResourceImportExtraction::AdjustPlayerFreeResourceImportExtraction() {
    throw "TODO: reconstruct 0x25ffad0";
}
// XP2 pending 0x23d3a30
const char * c6::resource_effects::AdjustPlayerFreeResourceImportExtraction::GetTypeName() {
    throw "TODO: reconstruct 0x23d3a30";
}
// XP2 pending 0x23d3a40
void c6::resource_effects::AdjustPlayerFreeResourceImportExtraction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d3a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFullAccessOneStrategic
// XP2 pending 0x24320c0
c6::resource_effects::AdjustPlayerFullAccessOneStrategic::~AdjustPlayerFullAccessOneStrategic() {
    throw "TODO: reconstruct 0x24320c0";
}
// XP2 pending 0x2495c60
c6::resource_effects::AdjustPlayerFullAccessOneStrategic::AdjustPlayerFullAccessOneStrategic() {
    throw "TODO: reconstruct 0x2495c60";
}
// XP2 pending 0x234e9a0
const char * c6::resource_effects::AdjustPlayerFullAccessOneStrategic::GetTypeName() {
    throw "TODO: reconstruct 0x234e9a0";
}
// XP2 pending 0x234e9b0
void c6::resource_effects::AdjustPlayerFullAccessOneStrategic::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234e9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerNoCapResource
// XP2 pending 0x2437ec0
c6::resource_effects::AdjustPlayerNoCapResource::~AdjustPlayerNoCapResource() {
    throw "TODO: reconstruct 0x2437ec0";
}
// XP2 pending 0x2601050
c6::resource_effects::AdjustPlayerNoCapResource::AdjustPlayerNoCapResource() {
    throw "TODO: reconstruct 0x2601050";
}
// XP2 pending 0x23d3e20
const char * c6::resource_effects::AdjustPlayerNoCapResource::GetTypeName() {
    throw "TODO: reconstruct 0x23d3e20";
}
// XP2 pending 0x23d3e30
void c6::resource_effects::AdjustPlayerNoCapResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d3e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities
// XP2 pending 0x2432270
c6::resource_effects::AdjustPlayerOwnedBonusResourceAmenities::~AdjustPlayerOwnedBonusResourceAmenities() {
    throw "TODO: reconstruct 0x2432270";
}
// XP2 pending 0x2499dc0
c6::resource_effects::AdjustPlayerOwnedBonusResourceAmenities::AdjustPlayerOwnedBonusResourceAmenities() {
    throw "TODO: reconstruct 0x2499dc0";
}
// XP2 pending 0x234f7e0
const char * c6::resource_effects::AdjustPlayerOwnedBonusResourceAmenities::GetTypeName() {
    throw "TODO: reconstruct 0x234f7e0";
}
// XP2 pending 0x234f7f0
void c6::resource_effects::AdjustPlayerOwnedBonusResourceAmenities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234f7f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities
// XP2 pending 0x2432290
c6::resource_effects::AdjustPlayerOwnedLuxuryAmenities::~AdjustPlayerOwnedLuxuryAmenities() {
    throw "TODO: reconstruct 0x2432290";
}
// XP2 pending 0x249a320
c6::resource_effects::AdjustPlayerOwnedLuxuryAmenities::AdjustPlayerOwnedLuxuryAmenities() {
    throw "TODO: reconstruct 0x249a320";
}
// XP2 pending 0x234f8c0
const char * c6::resource_effects::AdjustPlayerOwnedLuxuryAmenities::GetTypeName() {
    throw "TODO: reconstruct 0x234f8c0";
}
// XP2 pending 0x234f8d0
void c6::resource_effects::AdjustPlayerOwnedLuxuryAmenities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234f8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPreventHarvestResource
// XP2 pending 0x2437f20
c6::resource_effects::AdjustPlayerPreventHarvestResource::~AdjustPlayerPreventHarvestResource() {
    throw "TODO: reconstruct 0x2437f20";
}
// XP2 pending 0x2602070
c6::resource_effects::AdjustPlayerPreventHarvestResource::AdjustPlayerPreventHarvestResource() {
    throw "TODO: reconstruct 0x2602070";
}
// XP2 pending 0x23d4140
const char * c6::resource_effects::AdjustPlayerPreventHarvestResource::GetTypeName() {
    throw "TODO: reconstruct 0x23d4140";
}
// XP2 pending 0x23d4150
void c6::resource_effects::AdjustPlayerPreventHarvestResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d4150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerResourceAccumulationModifier
// XP2 pending 0x2437f60
c6::resource_effects::AdjustPlayerResourceAccumulationModifier::~AdjustPlayerResourceAccumulationModifier() {
    throw "TODO: reconstruct 0x2437f60";
}
// XP2 pending 0x2602b60
c6::resource_effects::AdjustPlayerResourceAccumulationModifier::AdjustPlayerResourceAccumulationModifier() {
    throw "TODO: reconstruct 0x2602b60";
}
// XP2 pending 0x23d42f0
const char * c6::resource_effects::AdjustPlayerResourceAccumulationModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23d42f0";
}
// XP2 pending 0x23d4300
void c6::resource_effects::AdjustPlayerResourceAccumulationModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d4300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerResourceStockpileCap
// XP2 pending 0x2437f80
c6::resource_effects::AdjustPlayerResourceStockpileCap::~AdjustPlayerResourceStockpileCap() {
    throw "TODO: reconstruct 0x2437f80";
}
// XP2 pending 0x26030c0
c6::resource_effects::AdjustPlayerResourceStockpileCap::AdjustPlayerResourceStockpileCap() {
    throw "TODO: reconstruct 0x26030c0";
}
// XP2 pending 0x23d4620
const char * c6::resource_effects::AdjustPlayerResourceStockpileCap::GetTypeName() {
    throw "TODO: reconstruct 0x23d4620";
}
// XP2 pending 0x23d4630
void c6::resource_effects::AdjustPlayerResourceStockpileCap::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d4630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceExtracted
// XP2 pending 0x2438b60
c6::resource_effects::GrantFreeResourceExtracted::~GrantFreeResourceExtracted() {
    throw "TODO: reconstruct 0x2438b60";
}
// XP2 pending 0x261ea60
c6::resource_effects::GrantFreeResourceExtracted::GrantFreeResourceExtracted() {
    throw "TODO: reconstruct 0x261ea60";
}
// XP2 pending 0x23dcb50
const char * c6::resource_effects::GrantFreeResourceExtracted::GetTypeName() {
    throw "TODO: reconstruct 0x23dcb50";
}
// XP2 pending 0x23dcb60
void c6::resource_effects::GrantFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dcb60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceFromUnitPlot
// XP2 pending 0x24344f0
c6::resource_effects::GrantFreeResourceFromUnitPlot::~GrantFreeResourceFromUnitPlot() {
    throw "TODO: reconstruct 0x24344f0";
}
// XP2 pending 0x24e6590
c6::resource_effects::GrantFreeResourceFromUnitPlot::GrantFreeResourceFromUnitPlot() {
    throw "TODO: reconstruct 0x24e6590";
}
// XP2 pending 0x236aca0
const char * c6::resource_effects::GrantFreeResourceFromUnitPlot::GetTypeName() {
    throw "TODO: reconstruct 0x236aca0";
}
// XP2 pending 0x236acb0
void c6::resource_effects::GrantFreeResourceFromUnitPlot::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236acb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceInCity
// XP2 pending 0x2434510
c6::resource_effects::GrantFreeResourceInCity::~GrantFreeResourceInCity() {
    throw "TODO: reconstruct 0x2434510";
}
// XP2 pending 0x24e6af0
c6::resource_effects::GrantFreeResourceInCity::GrantFreeResourceInCity() {
    throw "TODO: reconstruct 0x24e6af0";
}
// XP2 pending 0x236ade0
const char * c6::resource_effects::GrantFreeResourceInCity::GetTypeName() {
    throw "TODO: reconstruct 0x236ade0";
}
// XP2 pending 0x236adf0
void c6::resource_effects::GrantFreeResourceInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236adf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceVisibility
// XP2 pending 0x2434530
c6::resource_effects::GrantFreeResourceVisibility::~GrantFreeResourceVisibility() {
    throw "TODO: reconstruct 0x2434530";
}
// XP2 pending 0x24e7050
c6::resource_effects::GrantFreeResourceVisibility::GrantFreeResourceVisibility() {
    throw "TODO: reconstruct 0x24e7050";
}
// XP2 pending 0x236af20
const char * c6::resource_effects::GrantFreeResourceVisibility::GetTypeName() {
    throw "TODO: reconstruct 0x236af20";
}
// XP2 pending 0x236af30
void c6::resource_effects::GrantFreeResourceVisibility::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236af30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerFreeResourceExtracted
// XP2 pending 0x2438ba0
c6::resource_effects::GrantPlayerFreeResourceExtracted::~GrantPlayerFreeResourceExtracted() {
    throw "TODO: reconstruct 0x2438ba0";
}
// XP2 pending 0x261f520
c6::resource_effects::GrantPlayerFreeResourceExtracted::GrantPlayerFreeResourceExtracted() {
    throw "TODO: reconstruct 0x261f520";
}
// XP2 pending 0x23dcef0
const char * c6::resource_effects::GrantPlayerFreeResourceExtracted::GetTypeName() {
    throw "TODO: reconstruct 0x23dcef0";
}
// XP2 pending 0x23dcf00
void c6::resource_effects::GrantPlayerFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dcf00";
}
#endif // XP2 scaffold

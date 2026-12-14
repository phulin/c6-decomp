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
    /* XP2 assembly
    0x24375b0: push   rbx
    0x24375b1: mov    rbx,rdi
    0x24375b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24375b9: mov    rdi,rbx
    0x24375bc: pop    rbx
    0x24375bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24375b0";
}
// XP2 pending 0x25e94c0
c6::resource_effects::AdjustCityExtraAccumulate::AdjustCityExtraAccumulate() {
    /* XP2 assembly
    0x25e94c0: push   rbx
    0x25e94c1: mov    rbx,rdi
    0x25e94c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e94c9: mov    rax,QWORD PTR [rip+0x15271b8]        # 3b10688 <vtable for GameEffects::Effects::AdjustCityExtraAccumulate+0xb7de0>
    0x25e94d0: add    rax,0x10
    0x25e94d4: mov    QWORD PTR [rbx],rax
    0x25e94d7: pop    rbx
    0x25e94d8: ret
    */
    throw "TODO: reconstruct 0x25e94c0";
}
// XP2 pending 0x23ce6f0
const char * c6::resource_effects::AdjustCityExtraAccumulate::GetTypeName() {
    /* XP2 assembly
    0x23ce6f0: lea    rax,[rip+0xa43763]        # 2e11e5a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x3aa>
    0x23ce6f7: ret
    */
    throw "TODO: reconstruct 0x23ce6f0";
}
// XP2 pending 0x23ce700
void c6::resource_effects::AdjustCityExtraAccumulate::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce700: ret
    */
    throw "TODO: reconstruct 0x23ce700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity
// XP2 pending 0x24375d0
c6::resource_effects::AdjustCityExtraAccumulateForStrategicDiversity::~AdjustCityExtraAccumulateForStrategicDiversity() {
    /* XP2 assembly
    0x24375d0: push   rbx
    0x24375d1: mov    rbx,rdi
    0x24375d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24375d9: mov    rdi,rbx
    0x24375dc: pop    rbx
    0x24375dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24375d0";
}
// XP2 pending 0x25e9a20
c6::resource_effects::AdjustCityExtraAccumulateForStrategicDiversity::AdjustCityExtraAccumulateForStrategicDiversity() {
    /* XP2 assembly
    0x25e9a20: push   rbx
    0x25e9a21: mov    rbx,rdi
    0x25e9a24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e9a29: mov    rax,QWORD PTR [rip+0x1537030]        # 3b20a60 <vtable for GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity+0xc8118>
    0x25e9a30: add    rax,0x10
    0x25e9a34: mov    QWORD PTR [rbx],rax
    0x25e9a37: pop    rbx
    0x25e9a38: ret
    */
    throw "TODO: reconstruct 0x25e9a20";
}
// XP2 pending 0x23ce7d0
const char * c6::resource_effects::AdjustCityExtraAccumulateForStrategicDiversity::GetTypeName() {
    /* XP2 assembly
    0x23ce7d0: lea    rax,[rip+0xad3a57]        # 2ea222e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcafe>
    0x23ce7d7: ret
    */
    throw "TODO: reconstruct 0x23ce7d0";
}
// XP2 pending 0x23ce7e0
void c6::resource_effects::AdjustCityExtraAccumulateForStrategicDiversity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce7e0: ret
    */
    throw "TODO: reconstruct 0x23ce7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource
// XP2 pending 0x24375f0
c6::resource_effects::AdjustCityExtraAccumulateSpecificResource::~AdjustCityExtraAccumulateSpecificResource() {
    /* XP2 assembly
    0x24375f0: push   rbx
    0x24375f1: mov    rbx,rdi
    0x24375f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24375f9: mov    rdi,rbx
    0x24375fc: pop    rbx
    0x24375fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24375f0";
}
// XP2 pending 0x25e9f80
c6::resource_effects::AdjustCityExtraAccumulateSpecificResource::AdjustCityExtraAccumulateSpecificResource() {
    /* XP2 assembly
    0x25e9f80: push   rbx
    0x25e9f81: mov    rbx,rdi
    0x25e9f84: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e9f89: mov    rax,QWORD PTR [rip+0x151f910]        # 3b098a0 <vtable for GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource+0xb0eb8>
    0x25e9f90: add    rax,0x10
    0x25e9f94: mov    QWORD PTR [rbx],rax
    0x25e9f97: pop    rbx
    0x25e9f98: ret
    */
    throw "TODO: reconstruct 0x25e9f80";
}
// XP2 pending 0x23ce8b0
const char * c6::resource_effects::AdjustCityExtraAccumulateSpecificResource::GetTypeName() {
    /* XP2 assembly
    0x23ce8b0: lea    rax,[rip+0xad39b5]        # 2ea226c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcb3c>
    0x23ce8b7: ret
    */
    throw "TODO: reconstruct 0x23ce8b0";
}
// XP2 pending 0x23ce8c0
void c6::resource_effects::AdjustCityExtraAccumulateSpecificResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce8c0: ret
    */
    throw "TODO: reconstruct 0x23ce8c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity
// XP2 pending 0x2437610
c6::resource_effects::AdjustCityExtraAmenityForLuxuryDiversity::~AdjustCityExtraAmenityForLuxuryDiversity() {
    /* XP2 assembly
    0x2437610: push   rbx
    0x2437611: mov    rbx,rdi
    0x2437614: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437619: mov    rdi,rbx
    0x243761c: pop    rbx
    0x243761d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437610";
}
// XP2 pending 0x25ea4e0
c6::resource_effects::AdjustCityExtraAmenityForLuxuryDiversity::AdjustCityExtraAmenityForLuxuryDiversity() {
    /* XP2 assembly
    0x25ea4e0: push   rbx
    0x25ea4e1: mov    rbx,rdi
    0x25ea4e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ea4e9: mov    rax,QWORD PTR [rip+0x151d8c8]        # 3b07db8 <vtable for GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity+0xaf330>
    0x25ea4f0: add    rax,0x10
    0x25ea4f4: mov    QWORD PTR [rbx],rax
    0x25ea4f7: pop    rbx
    0x25ea4f8: ret
    */
    throw "TODO: reconstruct 0x25ea4e0";
}
// XP2 pending 0x23ce9d0
const char * c6::resource_effects::AdjustCityExtraAmenityForLuxuryDiversity::GetTypeName() {
    /* XP2 assembly
    0x23ce9d0: lea    rax,[rip+0xa434a9]        # 2e11e80 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x3d0>
    0x23ce9d7: ret
    */
    throw "TODO: reconstruct 0x23ce9d0";
}
// XP2 pending 0x23ce9e0
void c6::resource_effects::AdjustCityExtraAmenityForLuxuryDiversity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce9e0: ret
    */
    throw "TODO: reconstruct 0x23ce9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityResourceHarvestBonus
// XP2 pending 0x2435c30
c6::resource_effects::AdjustCityResourceHarvestBonus::~AdjustCityResourceHarvestBonus() {
    /* XP2 assembly
    0x2435c30: push   rbx
    0x2435c31: mov    rbx,rdi
    0x2435c34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435c39: mov    rdi,rbx
    0x2435c3c: pop    rbx
    0x2435c3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435c30";
}
// XP2 pending 0x257ddb0
c6::resource_effects::AdjustCityResourceHarvestBonus::AdjustCityResourceHarvestBonus() {
    /* XP2 assembly
    0x257ddb0: push   rbx
    0x257ddb1: mov    rbx,rdi
    0x257ddb4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257ddb9: mov    rax,QWORD PTR [rip+0x159ff28]        # 3b1dce8 <vtable for GameEffects::Effects::AdjustCityResourceHarvestBonus+0xccbd0>
    0x257ddc0: add    rax,0x10
    0x257ddc4: mov    QWORD PTR [rbx],rax
    0x257ddc7: pop    rbx
    0x257ddc8: ret
    */
    throw "TODO: reconstruct 0x257ddb0";
}
// XP2 pending 0x23a39a0
const char * c6::resource_effects::AdjustCityResourceHarvestBonus::GetTypeName() {
    /* XP2 assembly
    0x23a39a0: lea    rax,[rip+0xafa643]        # 2e9dfea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x88ba>
    0x23a39a7: ret
    */
    throw "TODO: reconstruct 0x23a39a0";
}
// XP2 pending 0x23a39b0
void c6::resource_effects::AdjustCityResourceHarvestBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a39b0: ret
    */
    throw "TODO: reconstruct 0x23a39b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier
// XP2 pending 0x24378d0
c6::resource_effects::AdjustExtraAccumaltionTerrainModifier::~AdjustExtraAccumaltionTerrainModifier() {
    /* XP2 assembly
    0x24378d0: push   rbx
    0x24378d1: mov    rbx,rdi
    0x24378d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24378d9: mov    rdi,rbx
    0x24378dc: pop    rbx
    0x24378dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24378d0";
}
// XP2 pending 0x25f1ae0
c6::resource_effects::AdjustExtraAccumaltionTerrainModifier::AdjustExtraAccumaltionTerrainModifier() {
    /* XP2 assembly
    0x25f1ae0: push   rbx
    0x25f1ae1: mov    rbx,rdi
    0x25f1ae4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f1ae9: mov    rax,QWORD PTR [rip+0x152a1e8]        # 3b1bcd8 <vtable for GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier+0xc24b0>
    0x25f1af0: add    rax,0x10
    0x25f1af4: mov    QWORD PTR [rbx],rax
    0x25f1af7: pop    rbx
    0x25f1af8: ret
    */
    throw "TODO: reconstruct 0x25f1ae0";
}
// XP2 pending 0x23d01c0
const char * c6::resource_effects::AdjustExtraAccumaltionTerrainModifier::GetTypeName() {
    /* XP2 assembly
    0x23d01c0: lea    rax,[rip+0xad2498]        # 2ea265f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf2f>
    0x23d01c7: ret
    */
    throw "TODO: reconstruct 0x23d01c0";
}
// XP2 pending 0x23d01d0
void c6::resource_effects::AdjustExtraAccumaltionTerrainModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d01d0: ret
    */
    throw "TODO: reconstruct 0x23d01d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanResource
// XP2 pending 0x2437cc0
c6::resource_effects::AdjustPlayerBanResource::~AdjustPlayerBanResource() {
    /* XP2 assembly
    0x2437cc0: push   rbx
    0x2437cc1: mov    rbx,rdi
    0x2437cc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437cc9: mov    rdi,rbx
    0x2437ccc: pop    rbx
    0x2437ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437cc0";
}
// XP2 pending 0x25fbef0
c6::resource_effects::AdjustPlayerBanResource::AdjustPlayerBanResource() {
    /* XP2 assembly
    0x25fbef0: push   rbx
    0x25fbef1: mov    rbx,rdi
    0x25fbef4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fbef9: mov    rax,QWORD PTR [rip+0x1515178]        # 3b11078 <vtable for GameEffects::Effects::AdjustPlayerBanResource+0xb6590>
    0x25fbf00: add    rax,0x10
    0x25fbf04: mov    QWORD PTR [rbx],rax
    0x25fbf07: pop    rbx
    0x25fbf08: ret
    */
    throw "TODO: reconstruct 0x25fbef0";
}
// XP2 pending 0x23d2b00
const char * c6::resource_effects::AdjustPlayerBanResource::GetTypeName() {
    /* XP2 assembly
    0x23d2b00: lea    rax,[rip+0xa3fd68]        # 2e1286f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xdbf>
    0x23d2b07: ret
    */
    throw "TODO: reconstruct 0x23d2b00";
}
// XP2 pending 0x23d2b10
void c6::resource_effects::AdjustPlayerBanResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2b10: ret
    */
    throw "TODO: reconstruct 0x23d2b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeResourceImport
// XP2 pending 0x24320a0
c6::resource_effects::AdjustPlayerFreeResourceImport::~AdjustPlayerFreeResourceImport() {
    /* XP2 assembly
    0x24320a0: push   rbx
    0x24320a1: mov    rbx,rdi
    0x24320a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24320a9: mov    rdi,rbx
    0x24320ac: pop    rbx
    0x24320ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24320a0";
}
// XP2 pending 0x2495700
c6::resource_effects::AdjustPlayerFreeResourceImport::AdjustPlayerFreeResourceImport() {
    /* XP2 assembly
    0x2495700: push   rbx
    0x2495701: mov    rbx,rdi
    0x2495704: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2495709: mov    rax,QWORD PTR [rip+0x1682430]        # 3b17b40 <vtable for GameEffects::Effects::AdjustPlayerFreeResourceImport+0xd8f88>
    0x2495710: add    rax,0x10
    0x2495714: mov    QWORD PTR [rbx],rax
    0x2495717: pop    rbx
    0x2495718: ret
    */
    throw "TODO: reconstruct 0x2495700";
}
// XP2 pending 0x234e880
const char * c6::resource_effects::AdjustPlayerFreeResourceImport::GetTypeName() {
    /* XP2 assembly
    0x234e880: lea    rax,[rip+0xb49732]        # 2e97fb9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2889>
    0x234e887: ret
    */
    throw "TODO: reconstruct 0x234e880";
}
// XP2 pending 0x234e890
void c6::resource_effects::AdjustPlayerFreeResourceImport::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e890: ret
    */
    throw "TODO: reconstruct 0x234e890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction
// XP2 pending 0x2437e40
c6::resource_effects::AdjustPlayerFreeResourceImportExtraction::~AdjustPlayerFreeResourceImportExtraction() {
    /* XP2 assembly
    0x2437e40: push   rbx
    0x2437e41: mov    rbx,rdi
    0x2437e44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437e49: mov    rdi,rbx
    0x2437e4c: pop    rbx
    0x2437e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437e40";
}
// XP2 pending 0x25ffad0
c6::resource_effects::AdjustPlayerFreeResourceImportExtraction::AdjustPlayerFreeResourceImportExtraction() {
    /* XP2 assembly
    0x25ffad0: push   rbx
    0x25ffad1: mov    rbx,rdi
    0x25ffad4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25ffad9: mov    rax,QWORD PTR [rip+0x151d7b0]        # 3b1d290 <vtable for GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction+0xc20a8>
    0x25ffae0: add    rax,0x10
    0x25ffae4: mov    QWORD PTR [rbx],rax
    0x25ffae7: pop    rbx
    0x25ffae8: ret
    */
    throw "TODO: reconstruct 0x25ffad0";
}
// XP2 pending 0x23d3a30
const char * c6::resource_effects::AdjustPlayerFreeResourceImportExtraction::GetTypeName() {
    /* XP2 assembly
    0x23d3a30: lea    rax,[rip+0xacf73d]        # 2ea3174 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xda44>
    0x23d3a37: ret
    */
    throw "TODO: reconstruct 0x23d3a30";
}
// XP2 pending 0x23d3a40
void c6::resource_effects::AdjustPlayerFreeResourceImportExtraction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3a40: ret
    */
    throw "TODO: reconstruct 0x23d3a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFullAccessOneStrategic
// XP2 pending 0x24320c0
c6::resource_effects::AdjustPlayerFullAccessOneStrategic::~AdjustPlayerFullAccessOneStrategic() {
    /* XP2 assembly
    0x24320c0: push   rbx
    0x24320c1: mov    rbx,rdi
    0x24320c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24320c9: mov    rdi,rbx
    0x24320cc: pop    rbx
    0x24320cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24320c0";
}
// XP2 pending 0x2495c60
c6::resource_effects::AdjustPlayerFullAccessOneStrategic::AdjustPlayerFullAccessOneStrategic() {
    /* XP2 assembly
    0x2495c60: push   rbx
    0x2495c61: mov    rbx,rdi
    0x2495c64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2495c69: mov    rax,QWORD PTR [rip+0x167db88]        # 3b137f8 <vtable for GameEffects::Effects::AdjustPlayerFullAccessOneStrategic+0xd4ba0>
    0x2495c70: add    rax,0x10
    0x2495c74: mov    QWORD PTR [rbx],rax
    0x2495c77: pop    rbx
    0x2495c78: ret
    */
    throw "TODO: reconstruct 0x2495c60";
}
// XP2 pending 0x234e9a0
const char * c6::resource_effects::AdjustPlayerFullAccessOneStrategic::GetTypeName() {
    /* XP2 assembly
    0x234e9a0: lea    rax,[rip+0xac3cb1]        # 2e12658 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xba8>
    0x234e9a7: ret
    */
    throw "TODO: reconstruct 0x234e9a0";
}
// XP2 pending 0x234e9b0
void c6::resource_effects::AdjustPlayerFullAccessOneStrategic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e9b0: push   rax
    0x234e9b1: lea    rsi,[rip+0xabc5f6]        # 2e0afae <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x20e>
    0x234e9b8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x234e9bd: lea    rsi,[rip+0xb4961f]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x234e9c4: mov    rdi,rax
    0x234e9c7: pop    rax
    0x234e9c8: jmp    1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    */
    throw "TODO: reconstruct 0x234e9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerNoCapResource
// XP2 pending 0x2437ec0
c6::resource_effects::AdjustPlayerNoCapResource::~AdjustPlayerNoCapResource() {
    /* XP2 assembly
    0x2437ec0: push   rbx
    0x2437ec1: mov    rbx,rdi
    0x2437ec4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ec9: mov    rdi,rbx
    0x2437ecc: pop    rbx
    0x2437ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437ec0";
}
// XP2 pending 0x2601050
c6::resource_effects::AdjustPlayerNoCapResource::AdjustPlayerNoCapResource() {
    /* XP2 assembly
    0x2601050: push   rbx
    0x2601051: mov    rbx,rdi
    0x2601054: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2601059: mov    rax,QWORD PTR [rip+0x1520aa0]        # 3b21b00 <vtable for GameEffects::Effects::AdjustPlayerNoCapResource+0xc6698>
    0x2601060: add    rax,0x10
    0x2601064: mov    QWORD PTR [rbx],rax
    0x2601067: pop    rbx
    0x2601068: ret
    */
    throw "TODO: reconstruct 0x2601050";
}
// XP2 pending 0x23d3e20
const char * c6::resource_effects::AdjustPlayerNoCapResource::GetTypeName() {
    /* XP2 assembly
    0x23d3e20: lea    rax,[rip+0xa3ec3e]        # 2e12a65 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfb5>
    0x23d3e27: ret
    */
    throw "TODO: reconstruct 0x23d3e20";
}
// XP2 pending 0x23d3e30
void c6::resource_effects::AdjustPlayerNoCapResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3e30: ret
    */
    throw "TODO: reconstruct 0x23d3e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities
// XP2 pending 0x2432270
c6::resource_effects::AdjustPlayerOwnedBonusResourceAmenities::~AdjustPlayerOwnedBonusResourceAmenities() {
    /* XP2 assembly
    0x2432270: push   rbx
    0x2432271: mov    rbx,rdi
    0x2432274: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432279: mov    rdi,rbx
    0x243227c: pop    rbx
    0x243227d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432270";
}
// XP2 pending 0x2499dc0
c6::resource_effects::AdjustPlayerOwnedBonusResourceAmenities::AdjustPlayerOwnedBonusResourceAmenities() {
    /* XP2 assembly
    0x2499dc0: push   rbx
    0x2499dc1: mov    rbx,rdi
    0x2499dc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2499dc9: mov    rax,QWORD PTR [rip+0x16788c8]        # 3b12698 <vtable for GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities+0xd32c0>
    0x2499dd0: add    rax,0x10
    0x2499dd4: mov    QWORD PTR [rbx],rax
    0x2499dd7: pop    rbx
    0x2499dd8: ret
    */
    throw "TODO: reconstruct 0x2499dc0";
}
// XP2 pending 0x234f7e0
const char * c6::resource_effects::AdjustPlayerOwnedBonusResourceAmenities::GetTypeName() {
    /* XP2 assembly
    0x234f7e0: lea    rax,[rip+0xb48a1f]        # 2e98206 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2ad6>
    0x234f7e7: ret
    */
    throw "TODO: reconstruct 0x234f7e0";
}
// XP2 pending 0x234f7f0
void c6::resource_effects::AdjustPlayerOwnedBonusResourceAmenities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f7f0: ret
    */
    throw "TODO: reconstruct 0x234f7f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities
// XP2 pending 0x2432290
c6::resource_effects::AdjustPlayerOwnedLuxuryAmenities::~AdjustPlayerOwnedLuxuryAmenities() {
    /* XP2 assembly
    0x2432290: push   rbx
    0x2432291: mov    rbx,rdi
    0x2432294: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432299: mov    rdi,rbx
    0x243229c: pop    rbx
    0x243229d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432290";
}
// XP2 pending 0x249a320
c6::resource_effects::AdjustPlayerOwnedLuxuryAmenities::AdjustPlayerOwnedLuxuryAmenities() {
    /* XP2 assembly
    0x249a320: push   rbx
    0x249a321: mov    rbx,rdi
    0x249a324: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249a329: mov    rax,QWORD PTR [rip+0x16724d0]        # 3b0c800 <vtable for GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities+0xcd388>
    0x249a330: add    rax,0x10
    0x249a334: mov    QWORD PTR [rbx],rax
    0x249a337: pop    rbx
    0x249a338: ret
    */
    throw "TODO: reconstruct 0x249a320";
}
// XP2 pending 0x234f8c0
const char * c6::resource_effects::AdjustPlayerOwnedLuxuryAmenities::GetTypeName() {
    /* XP2 assembly
    0x234f8c0: lea    rax,[rip+0xb48972]        # 2e98239 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b09>
    0x234f8c7: ret
    */
    throw "TODO: reconstruct 0x234f8c0";
}
// XP2 pending 0x234f8d0
void c6::resource_effects::AdjustPlayerOwnedLuxuryAmenities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f8d0: ret
    */
    throw "TODO: reconstruct 0x234f8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPreventHarvestResource
// XP2 pending 0x2437f20
c6::resource_effects::AdjustPlayerPreventHarvestResource::~AdjustPlayerPreventHarvestResource() {
    /* XP2 assembly
    0x2437f20: push   rbx
    0x2437f21: mov    rbx,rdi
    0x2437f24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437f29: mov    rdi,rbx
    0x2437f2c: pop    rbx
    0x2437f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437f20";
}
// XP2 pending 0x2602070
c6::resource_effects::AdjustPlayerPreventHarvestResource::AdjustPlayerPreventHarvestResource() {
    /* XP2 assembly
    0x2602070: push   rbx
    0x2602071: mov    rbx,rdi
    0x2602074: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2602079: mov    rax,QWORD PTR [rip+0x151b078]        # 3b1d0f8 <vtable for GameEffects::Effects::AdjustPlayerPreventHarvestResource+0xc1ab0>
    0x2602080: add    rax,0x10
    0x2602084: mov    QWORD PTR [rbx],rax
    0x2602087: pop    rbx
    0x2602088: ret
    */
    throw "TODO: reconstruct 0x2602070";
}
// XP2 pending 0x23d4140
const char * c6::resource_effects::AdjustPlayerPreventHarvestResource::GetTypeName() {
    /* XP2 assembly
    0x23d4140: lea    rax,[rip+0xacf11d]        # 2ea3264 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb34>
    0x23d4147: ret
    */
    throw "TODO: reconstruct 0x23d4140";
}
// XP2 pending 0x23d4150
void c6::resource_effects::AdjustPlayerPreventHarvestResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4150: ret
    */
    throw "TODO: reconstruct 0x23d4150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerResourceAccumulationModifier
// XP2 pending 0x2437f60
c6::resource_effects::AdjustPlayerResourceAccumulationModifier::~AdjustPlayerResourceAccumulationModifier() {
    /* XP2 assembly
    0x2437f60: push   rbx
    0x2437f61: mov    rbx,rdi
    0x2437f64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437f69: mov    rdi,rbx
    0x2437f6c: pop    rbx
    0x2437f6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437f60";
}
// XP2 pending 0x2602b60
c6::resource_effects::AdjustPlayerResourceAccumulationModifier::AdjustPlayerResourceAccumulationModifier() {
    /* XP2 assembly
    0x2602b60: push   rbx
    0x2602b61: mov    rbx,rdi
    0x2602b64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2602b69: mov    rax,QWORD PTR [rip+0x1514348]        # 3b16eb8 <vtable for GameEffects::Effects::AdjustPlayerResourceAccumulationModifier+0xbb730>
    0x2602b70: add    rax,0x10
    0x2602b74: mov    QWORD PTR [rbx],rax
    0x2602b77: pop    rbx
    0x2602b78: ret
    */
    throw "TODO: reconstruct 0x2602b60";
}
// XP2 pending 0x23d42f0
const char * c6::resource_effects::AdjustPlayerResourceAccumulationModifier::GetTypeName() {
    /* XP2 assembly
    0x23d42f0: lea    rax,[rip+0xa3e7e2]        # 2e12ad9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1029>
    0x23d42f7: ret
    */
    throw "TODO: reconstruct 0x23d42f0";
}
// XP2 pending 0x23d4300
void c6::resource_effects::AdjustPlayerResourceAccumulationModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4300: push   rbx
    0x23d4301: mov    rbx,rdi
    0x23d4304: lea    rsi,[rip+0xacefbf]        # 2ea32ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb9a>
    0x23d430b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d4310: mov    rdi,rbx
    0x23d4313: call   1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    0x23d4318: lea    rsi,[rip+0xacefd4]        # 2ea32f3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdbc3>
    0x23d431f: mov    rdi,rbx
    0x23d4322: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d4327: lea    rsi,[rip+0xbac9c5]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x23d432e: mov    rdi,rbx
    0x23d4331: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d4336: lea    rsi,[rip+0xace53e]        # 2ea287b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd14b>
    0x23d433d: mov    rdi,rax
    0x23d4340: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d4345: lea    rsi,[rip+0xbab711]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23d434c: mov    rdi,rax
    0x23d434f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d4354: lea    rsi,[rip+0xacf047]        # 2ea33a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdc72>
    0x23d435b: mov    rdi,rax
    0x23d435e: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23d4363: lea    rsi,[rip+0xac484c]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d436a: mov    rdi,rbx
    0x23d436d: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d4372: lea    rsi,[rip+0xacf02c]        # 2ea33a5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdc75>
    0x23d4379: mov    rdi,rax
    0x23d437c: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d4381: lea    rsi,[rip+0xbac164]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d4388: mov    rdi,rax
    0x23d438b: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d4390: xor    esi,esi
    0x23d4392: mov    rdi,rax
    0x23d4395: pop    rbx
    0x23d4396: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23d4300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerResourceStockpileCap
// XP2 pending 0x2437f80
c6::resource_effects::AdjustPlayerResourceStockpileCap::~AdjustPlayerResourceStockpileCap() {
    /* XP2 assembly
    0x2437f80: push   rbx
    0x2437f81: mov    rbx,rdi
    0x2437f84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437f89: mov    rdi,rbx
    0x2437f8c: pop    rbx
    0x2437f8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437f80";
}
// XP2 pending 0x26030c0
c6::resource_effects::AdjustPlayerResourceStockpileCap::AdjustPlayerResourceStockpileCap() {
    /* XP2 assembly
    0x26030c0: push   rbx
    0x26030c1: mov    rbx,rdi
    0x26030c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26030c9: mov    rax,QWORD PTR [rip+0x150e040]        # 3b11110 <vtable for GameEffects::Effects::AdjustPlayerResourceStockpileCap+0xb58e8>
    0x26030d0: add    rax,0x10
    0x26030d4: mov    QWORD PTR [rbx],rax
    0x26030d7: pop    rbx
    0x26030d8: ret
    */
    throw "TODO: reconstruct 0x26030c0";
}
// XP2 pending 0x23d4620
const char * c6::resource_effects::AdjustPlayerResourceStockpileCap::GetTypeName() {
    /* XP2 assembly
    0x23d4620: lea    rax,[rip+0xa3dfaa]        # 2e125d1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb21>
    0x23d4627: ret
    */
    throw "TODO: reconstruct 0x23d4620";
}
// XP2 pending 0x23d4630
void c6::resource_effects::AdjustPlayerResourceStockpileCap::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4630: ret
    */
    throw "TODO: reconstruct 0x23d4630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceExtracted
// XP2 pending 0x2438b60
c6::resource_effects::GrantFreeResourceExtracted::~GrantFreeResourceExtracted() {
    /* XP2 assembly
    0x2438b60: push   rbx
    0x2438b61: mov    rbx,rdi
    0x2438b64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438b69: mov    rdi,rbx
    0x2438b6c: pop    rbx
    0x2438b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438b60";
}
// XP2 pending 0x261ea60
c6::resource_effects::GrantFreeResourceExtracted::GrantFreeResourceExtracted() {
    /* XP2 assembly
    0x261ea60: push   rbx
    0x261ea61: mov    rbx,rdi
    0x261ea64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x261ea69: mov    rax,QWORD PTR [rip+0x14f0518]        # 3b0ef88 <vtable for GameEffects::Effects::GrantFreeResourceExtracted+0xb0350>
    0x261ea70: add    rax,0x10
    0x261ea74: mov    QWORD PTR [rbx],rax
    0x261ea77: pop    rbx
    0x261ea78: ret
    */
    throw "TODO: reconstruct 0x261ea60";
}
// XP2 pending 0x23dcb50
const char * c6::resource_effects::GrantFreeResourceExtracted::GetTypeName() {
    /* XP2 assembly
    0x23dcb50: lea    rax,[rip+0xa36e78]        # 2e139cf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f1f>
    0x23dcb57: ret
    */
    throw "TODO: reconstruct 0x23dcb50";
}
// XP2 pending 0x23dcb60
void c6::resource_effects::GrantFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dcb60: ret
    */
    throw "TODO: reconstruct 0x23dcb60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceFromUnitPlot
// XP2 pending 0x24344f0
c6::resource_effects::GrantFreeResourceFromUnitPlot::~GrantFreeResourceFromUnitPlot() {
    /* XP2 assembly
    0x24344f0: push   rbx
    0x24344f1: mov    rbx,rdi
    0x24344f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24344f9: mov    rdi,rbx
    0x24344fc: pop    rbx
    0x24344fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24344f0";
}
// XP2 pending 0x24e6590
c6::resource_effects::GrantFreeResourceFromUnitPlot::GrantFreeResourceFromUnitPlot() {
    /* XP2 assembly
    0x24e6590: push   rbx
    0x24e6591: mov    rbx,rdi
    0x24e6594: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e6599: mov    rax,QWORD PTR [rip+0x162d260]        # 3b13800 <vtable for GameEffects::Effects::GrantFreeResourceFromUnitPlot+0xcb448>
    0x24e65a0: add    rax,0x10
    0x24e65a4: mov    QWORD PTR [rbx],rax
    0x24e65a7: pop    rbx
    0x24e65a8: ret
    */
    throw "TODO: reconstruct 0x24e6590";
}
// XP2 pending 0x236aca0
const char * c6::resource_effects::GrantFreeResourceFromUnitPlot::GetTypeName() {
    /* XP2 assembly
    0x236aca0: lea    rax,[rip+0xb30258]        # 2e9aeff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57cf>
    0x236aca7: ret
    */
    throw "TODO: reconstruct 0x236aca0";
}
// XP2 pending 0x236acb0
void c6::resource_effects::GrantFreeResourceFromUnitPlot::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236acb0: ret
    */
    throw "TODO: reconstruct 0x236acb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceInCity
// XP2 pending 0x2434510
c6::resource_effects::GrantFreeResourceInCity::~GrantFreeResourceInCity() {
    /* XP2 assembly
    0x2434510: push   rbx
    0x2434511: mov    rbx,rdi
    0x2434514: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434519: mov    rdi,rbx
    0x243451c: pop    rbx
    0x243451d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434510";
}
// XP2 pending 0x24e6af0
c6::resource_effects::GrantFreeResourceInCity::GrantFreeResourceInCity() {
    /* XP2 assembly
    0x24e6af0: push   rbx
    0x24e6af1: mov    rbx,rdi
    0x24e6af4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e6af9: mov    rax,QWORD PTR [rip+0x16344f8]        # 3b1aff8 <vtable for GameEffects::Effects::GrantFreeResourceInCity+0xd2ba0>
    0x24e6b00: add    rax,0x10
    0x24e6b04: mov    QWORD PTR [rbx],rax
    0x24e6b07: pop    rbx
    0x24e6b08: ret
    */
    throw "TODO: reconstruct 0x24e6af0";
}
// XP2 pending 0x236ade0
const char * c6::resource_effects::GrantFreeResourceInCity::GetTypeName() {
    /* XP2 assembly
    0x236ade0: lea    rax,[rip+0xb30142]        # 2e9af29 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57f9>
    0x236ade7: ret
    */
    throw "TODO: reconstruct 0x236ade0";
}
// XP2 pending 0x236adf0
void c6::resource_effects::GrantFreeResourceInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236adf0: ret
    */
    throw "TODO: reconstruct 0x236adf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceVisibility
// XP2 pending 0x2434530
c6::resource_effects::GrantFreeResourceVisibility::~GrantFreeResourceVisibility() {
    /* XP2 assembly
    0x2434530: push   rbx
    0x2434531: mov    rbx,rdi
    0x2434534: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434539: mov    rdi,rbx
    0x243453c: pop    rbx
    0x243453d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434530";
}
// XP2 pending 0x24e7050
c6::resource_effects::GrantFreeResourceVisibility::GrantFreeResourceVisibility() {
    /* XP2 assembly
    0x24e7050: push   rbx
    0x24e7051: mov    rbx,rdi
    0x24e7054: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e7059: mov    rax,QWORD PTR [rip+0x1629980]        # 3b109e0 <vtable for GameEffects::Effects::GrantFreeResourceVisibility+0xc84e8>
    0x24e7060: add    rax,0x10
    0x24e7064: mov    QWORD PTR [rbx],rax
    0x24e7067: pop    rbx
    0x24e7068: ret
    */
    throw "TODO: reconstruct 0x24e7050";
}
// XP2 pending 0x236af20
const char * c6::resource_effects::GrantFreeResourceVisibility::GetTypeName() {
    /* XP2 assembly
    0x236af20: lea    rax,[rip+0xaa8acd]        # 2e139f4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f44>
    0x236af27: ret
    */
    throw "TODO: reconstruct 0x236af20";
}
// XP2 pending 0x236af30
void c6::resource_effects::GrantFreeResourceVisibility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236af30: ret
    */
    throw "TODO: reconstruct 0x236af30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerFreeResourceExtracted
// XP2 pending 0x2438ba0
c6::resource_effects::GrantPlayerFreeResourceExtracted::~GrantPlayerFreeResourceExtracted() {
    /* XP2 assembly
    0x2438ba0: push   rbx
    0x2438ba1: mov    rbx,rdi
    0x2438ba4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438ba9: mov    rdi,rbx
    0x2438bac: pop    rbx
    0x2438bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438ba0";
}
// XP2 pending 0x261f520
c6::resource_effects::GrantPlayerFreeResourceExtracted::GrantPlayerFreeResourceExtracted() {
    /* XP2 assembly
    0x261f520: push   rbx
    0x261f521: mov    rbx,rdi
    0x261f524: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261f529: mov    rax,QWORD PTR [rip+0x1500ad8]        # 3b20008 <vtable for GameEffects::Effects::GrantPlayerFreeResourceExtracted+0xc1290>
    0x261f530: add    rax,0x10
    0x261f534: mov    QWORD PTR [rbx],rax
    0x261f537: pop    rbx
    0x261f538: ret
    */
    throw "TODO: reconstruct 0x261f520";
}
// XP2 pending 0x23dcef0
const char * c6::resource_effects::GrantPlayerFreeResourceExtracted::GetTypeName() {
    /* XP2 assembly
    0x23dcef0: lea    rax,[rip+0xac761f]        # 2ea4516 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xede6>
    0x23dcef7: ret
    */
    throw "TODO: reconstruct 0x23dcef0";
}
// XP2 pending 0x23dcf00
void c6::resource_effects::GrantPlayerFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dcf00: ret
    */
    throw "TODO: reconstruct 0x23dcf00";
}
#endif // XP2 scaffold

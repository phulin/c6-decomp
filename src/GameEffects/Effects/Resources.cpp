#include "GameEffects/Effects/Resources.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameEffects/Effects/Player.hpp"

#include <stdexcept>

namespace Simulation::FoundCity {
namespace {

Id add(Id a, Id b) { return Id(Hash(a) + Hash(b)); }

std::size_t yield_count(const GameCore::City::Resources& resources) {
    if (!resources.rates) return 0;
    const auto& yields = resources.rates->rules.defs.yields;
    return yields.empty() ? 6 : yields.size();
}

} // namespace

void BindResourcePlots(GameCore::City::Instance& record, std::span<const GameCore::Map::Plot::CityAttributes> plots) {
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
    record.EditTrade().resources = resources.area ? &resources : nullptr;
    record.growth.amenities.area = resources.area ? &*resources.area : nullptr;
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x24222e0
Resources& Instance::EditResources() { MarkEdited(&resources); return resources; }

// Linux XP2 RVA 0x28c65d0
void Resources::Initialize(Instance& record, std::span<const GameCore::Map::Plot::CityAttributes> plots) {
    parent = &record;
    harvest_bonus = 0;
    const auto yields = Simulation::FoundCity::yield_count(*this);
    by_count = {std::vector<Simulation::FoundCity::Id>(yields)};
    by_type = {std::vector<Simulation::FoundCity::Id>(yields)};
    extra = diversity_bonus = 0;
    record.growth.amenities.extra_per_local_luxury = 0;
    terrain_modifiers.assign(rates ? rates->rules.defs.terrains.size() : 0, 0);
    specific_modifiers.assign(rates ? rates->rules.defs.resources.size() : 0, 0);
    Simulation::FoundCity::BindResourcePlots(record, plots);
}

// Linux XP2 RVA 0x28c6da0
const Instance& Resources::GetCity() const {
    if (!parent) throw std::logic_error("city resources have no parent");
    return *parent;
}

// Linux XP2 RVA 0x28c6780
Simulation::FoundCity::Id Resources::CountLocalResources(Simulation::FoundCity::Hash resource_class) const {
    const auto& record = GetCity();
    const auto& tiles = area.value();
    const auto& rules = tiles.rules;
    Simulation::FoundCity::Id count = 0;
    for (Simulation::FoundCity::Hash i = 0; i < Simulation::FoundCity::CityHexspace::GetNumPlots(); ++i) {
        const auto* plot = Simulation::FoundCity::CityHexspace::GetPlotFromCityIndex(rules.map, record, i);
        if (!plot) continue;
        const auto* working = tiles.GetWorkingCity(plot->location);
        if (!working || working->key.id != record.GetID()) continue;
        const auto type = rules.GetVisibleResource(record.GetOwner(), tiles.GetResourceType(rules.plots.at(plot->index)));
        if (type == -1) continue;
        switch (resource_class) {
        case 0xa3fcd07b: // Bonus
        case 0xa9f06a65: // Luxury
        case 0xc163880a: // Strategic
        case Simulation::PlotYield::artifact_class:
            if (tiles.GetResourceClassTypeHash(rules.defs.resources.at(type)) == resource_class) ++count;
            break;
        }
    }
    return count;
}

// Linux XP2 RVA 0x24222f0
void Resources::ChangeResourceYieldByCount(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta) {
    by_count[yield] = Simulation::FoundCity::add(by_count[yield], delta);
}

// Linux XP2 RVA 0x2423340
void Resources::ChangeYieldByNumberOfResources(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta) {
    by_type[yield] = Simulation::FoundCity::add(by_type[yield], delta);
}

// Linux XP2 RVA 0x28c6fb0
Simulation::FoundCity::Id Resources::GetResourceYieldByCount(Simulation::FoundCity::Id yield) const { return by_count[yield]; }

// Linux XP2 RVA 0x28c6fc0
Simulation::FoundCity::Id Resources::GetYieldByNumberOfResources(Simulation::FoundCity::Id yield) const { return by_type[yield]; }

// Linux XP2 RVA 0x2be5980
Simulation::FoundCity::Id Resources::GetHarvestBonusModifier() const { return harvest_bonus; }

// Linux XP2 RVA 0x24286c0
void Resources::ChangeHarvestBonusModifier(Simulation::FoundCity::Id delta) {
    harvest_bonus = Simulation::FoundCity::add(harvest_bonus, delta);
}

// Linux XP2 RVA 0x242b280
void Resources::ChangeExtraAccumulationModifier(Simulation::FoundCity::Id delta) {
    extra = Simulation::FoundCity::add(extra, delta);
}

// Linux XP2 RVA 0x242b2a0
void Resources::ChangeExtraAccumulationForStrategicDiversityModifier(Simulation::FoundCity::Id delta) {
    diversity_bonus = Simulation::FoundCity::add(diversity_bonus, delta);
}

// Linux XP2 RVA 0x242b2c0
void Resources::ChangeExtraAccumulationSpecificResourceModifier(Simulation::FoundCity::Id resource, Simulation::FoundCity::Id delta) {
    auto& value = specific_modifiers.at(resource);
    value = Simulation::FoundCity::add(value, delta);
}

// Linux XP2 RVA 0x242b6d0
void Resources::ChangeExtraAccumulationTerrainModifier(Simulation::FoundCity::Id terrain, Simulation::FoundCity::Id delta) {
    auto& value = terrain_modifiers.at(terrain);
    value = Simulation::FoundCity::add(value, delta);
}

} // namespace GameCore::City

namespace Simulation::ResourceModifiers {
namespace {

Id negate(Id amount) { return Id(0u - std::uint32_t(amount)); }

void change_accumulation(GameCore::Player::Resources& player, Id resource, Id delta) {
    if (resource != -1) {
        player.ChangeExtraAccumulationModifier(resource, delta);
        return;
    }
    for (Id i = 0; i < std::ssize(player.Stock()); ++i) {
        if (player.Accumulates(i)) player.ChangeExtraAccumulationModifier(i, delta);
    }
}

bool change_cap(GameCore::Player::Resources& player, Id resource, Id delta, const ResourceEffects& effects) {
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

using PlayerEffects::AsInt;

namespace {
void grant_resource(GameCore::Player::Improvements& player, Id resource, Id amount) {
    if (!player.stock) throw std::logic_error("missing grant resource account");
    player.stock->ChangeFreeResources(resource, amount, player.effects);
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236acc0
bool GrantFreeResourceFromUnitPlot::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x236ad40
bool GrantFreeResourceFromUnitPlot::Apply(const GameCore::Unit::Instance& unit, GameCore::Map::Improvement::Builder& world) const {
    const auto& rules = world.yields;
    const Simulation::ResourceModifiers::Id owner = unit.GetOwner();
    const auto* plot = unit.GetPlot(rules.map);
    if (plot) {
        const Simulation::ResourceModifiers::Id type = rules.GetVisibleResource(owner, Simulation::GrowthPlots::GetResourceType(rules.plots.at(plot->index)));
        if (type != -1) Simulation::ResourceModifiers::grant_resource(world.players.at(owner), type, amount);
    }
    return false;
}

// Linux XP2 RVA 0x236adc0
bool GrantFreeResourceFromUnitPlot::Remove() const { return false; }

// Linux XP2 RVA 0x236add0
bool GrantFreeResourceFromUnitPlot::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236ae00
bool GrantFreeResourceInCity::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x236aec0
bool GrantFreeResourceInCity::Apply(const GameCore::City::Instance& city, GameCore::Map::Improvement::Builder& world) const {
    Simulation::ResourceModifiers::grant_resource(world.players.at(city.GetOwner()), resource, amount);
    return true;
}

// Linux XP2 RVA 0x236aef0
bool GrantFreeResourceInCity::Remove(const GameCore::City::Instance& city, GameCore::Map::Improvement::Builder& world) const {
    Simulation::ResourceModifiers::grant_resource(world.players.at(city.GetOwner()), resource, Simulation::ResourceModifiers::negate(amount));
    return true;
}

// Linux XP2 RVA 0x236af40
bool GrantFreeResourceVisibility::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x236afb0
bool GrantFreeResourceVisibility::Apply(Simulation::ResourceReveal::Resources& player) const {
    player.SetFreeResourceVisibility(resource);
    return false;
}

// Linux XP2 RVA 0x236afd0
bool GrantFreeResourceVisibility::Remove() const { return false; }

// Linux XP2 RVA 0x236afe0
bool GrantFreeResourceVisibility::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a39c0
bool AdjustCityResourceHarvestBonus::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a3a40
bool AdjustCityResourceHarvestBonus::Apply(GameCore::City::Instance& city) const {
    city.EditResources().ChangeHarvestBonusModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a3a60
bool AdjustCityResourceHarvestBonus::Remove(GameCore::City::Instance& city) const {
    city.EditResources().ChangeHarvestBonusModifier(Simulation::ResourceModifiers::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ce710
bool AdjustCityExtraAccumulate::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23ce790
bool AdjustCityExtraAccumulate::Apply(GameCore::City::Instance& city) const {
    city.EditResources().ChangeExtraAccumulationModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23ce7b0
bool AdjustCityExtraAccumulate::Remove(GameCore::City::Instance& city) const {
    city.EditResources().ChangeExtraAccumulationModifier(Simulation::ResourceModifiers::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ce7f0
bool AdjustCityExtraAccumulateForStrategicDiversity::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23ce870
bool AdjustCityExtraAccumulateForStrategicDiversity::Apply(GameCore::City::Instance& city) const {
    city.EditResources().ChangeExtraAccumulationForStrategicDiversityModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23ce890
bool AdjustCityExtraAccumulateForStrategicDiversity::Remove(GameCore::City::Instance& city) const {
    city.EditResources().ChangeExtraAccumulationForStrategicDiversityModifier(Simulation::ResourceModifiers::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ce8d0
bool AdjustCityExtraAccumulateSpecificResource::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23ce990
bool AdjustCityExtraAccumulateSpecificResource::Apply(GameCore::City::Instance& city) const {
    city.EditResources().ChangeExtraAccumulationSpecificResourceModifier(resource, amount);
    return true;
}

// Linux XP2 RVA 0x23ce9b0
bool AdjustCityExtraAccumulateSpecificResource::Remove(GameCore::City::Instance& city) const {
    city.EditResources().ChangeExtraAccumulationSpecificResourceModifier(resource, Simulation::ResourceModifiers::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ce9f0
bool AdjustCityExtraAmenityForLuxuryDiversity::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23cea70
bool AdjustCityExtraAmenityForLuxuryDiversity::Apply(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeExtraAmenityModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cea90
bool AdjustCityExtraAmenityForLuxuryDiversity::Remove(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeExtraAmenityModifier(Simulation::ResourceModifiers::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d01e0
bool AdjustExtraAccumaltionTerrainModifier::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    terrain = args.terrain_type;
    return true;
}

// Linux XP2 RVA 0x23d02a0
bool AdjustExtraAccumaltionTerrainModifier::Apply(GameCore::City::Instance& city) const {
    city.EditResources().ChangeExtraAccumulationTerrainModifier(terrain, amount);
    return true;
}

// Linux XP2 RVA 0x23d02c0
bool AdjustExtraAccumaltionTerrainModifier::Remove(GameCore::City::Instance& city) const {
    city.EditResources().ChangeExtraAccumulationTerrainModifier(terrain, Simulation::ResourceModifiers::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d4160
bool AdjustPlayerPreventHarvestResource::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    enabled = args.enable;
    return true;
}

// Linux XP2 RVA 0x23d41c0
bool AdjustPlayerPreventHarvestResource::Apply(GameCore::Player::Resources& player) const {
    player.ChangePreventHarvestResource(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d41f0
bool AdjustPlayerPreventHarvestResource::Remove(GameCore::Player::Resources& player) const {
    player.ChangePreventHarvestResource(enabled ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d43a0
bool AdjustPlayerResourceAccumulationModifier::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23d4460
bool AdjustPlayerResourceAccumulationModifier::Apply(GameCore::Player::Resources& player) const {
    Simulation::ResourceModifiers::change_accumulation(player, resource, amount);
    return true;
}

// Linux XP2 RVA 0x23d4540
bool AdjustPlayerResourceAccumulationModifier::Remove(GameCore::Player::Resources& player) const {
    Simulation::ResourceModifiers::change_accumulation(player, resource, Simulation::ResourceModifiers::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d4640
bool AdjustPlayerResourceStockpileCap::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    resource = args.resource_type;
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d4700
bool AdjustPlayerResourceStockpileCap::Apply(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects) const {
    return Simulation::ResourceModifiers::change_cap(player, resource, amount, effects);
}

// Linux XP2 RVA 0x23d4890
bool AdjustPlayerResourceStockpileCap::Remove(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects) const {
    return Simulation::ResourceModifiers::change_cap(player, resource, Simulation::ResourceModifiers::negate(amount), effects);
}

// Linux XP2 RVA 0x23d3a50
bool AdjustPlayerFreeResourceImportExtraction::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23d3b10
bool AdjustPlayerFreeResourceImportExtraction::Apply(GameCore::Player::Resources& player) const {
    player.ChangeImportResourceExtracted(resource, amount);
    return true;
}

// Linux XP2 RVA 0x23d3b30
bool AdjustPlayerFreeResourceImportExtraction::Remove(GameCore::Player::Resources& player) const {
    player.ChangeImportResourceExtracted(resource, Simulation::ResourceModifiers::negate(amount));
    return true;
}

// Linux XP2 RVA 0x234e8a0
bool AdjustPlayerFreeResourceImport::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x234e960
bool AdjustPlayerFreeResourceImport::Apply(Simulation::Deals::Player& player) const {
    player.BeginImportResource(resource, amount);
    return true;
}

// Linux XP2 RVA 0x234e980
bool AdjustPlayerFreeResourceImport::Remove(Simulation::Deals::Player& player) const {
    player.EndImportResource(resource, amount);
    return true;
}

// Linux XP2 RVA 0x23d2b20
bool AdjustPlayerBanResource::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23d2b90
bool AdjustPlayerBanResource::Apply(GameCore::Player::Resources& player) const {
    player.ChangeBannedResource(resource, 1);
    return true;
}

// Linux XP2 RVA 0x23d2bb0
bool AdjustPlayerBanResource::Remove(GameCore::Player::Resources& player) const {
    player.ChangeBannedResource(resource, -1);
    return true;
}

// Linux XP2 RVA 0x23d3e40
bool AdjustPlayerNoCapResource::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23d3eb0
bool AdjustPlayerNoCapResource::Apply(GameCore::Player::Resources& player) const {
    player.ChangeNoCapResource(resource, 1);
    return true;
}

// Linux XP2 RVA 0x23d3ed0
bool AdjustPlayerNoCapResource::Remove(GameCore::Player::Resources& player) const {
    player.ChangeNoCapResource(resource, -1);
    return true;
}

// Linux XP2 RVA 0x234e9d0
bool AdjustPlayerFullAccessOneStrategic::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    access = args.access;
    return true;
}

// Linux XP2 RVA 0x234ea30
bool AdjustPlayerFullAccessOneStrategic::Apply(GameCore::Player::Resources& player) const {
    player.SetFullAccessOneStrategic(access);
    return true;
}

// Linux XP2 RVA 0x234ea50
bool AdjustPlayerFullAccessOneStrategic::Remove(GameCore::Player::Resources& player) const {
    player.SetFullAccessOneStrategic(!access);
    return true;
}

// Linux XP2 RVA 0x234f800
bool AdjustPlayerOwnedBonusResourceAmenities::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234f880
bool AdjustPlayerOwnedBonusResourceAmenities::Apply(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects) const {
    player.ChangeExtraAmenitiesPerOwnedBonusResource(amount, effects);
    return true;
}

// Linux XP2 RVA 0x234f8a0
bool AdjustPlayerOwnedBonusResourceAmenities::Remove(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects) const {
    player.ChangeExtraAmenitiesPerOwnedBonusResource(Simulation::ResourceModifiers::negate(amount), effects);
    return true;
}

// Linux XP2 RVA 0x234f8e0
bool AdjustPlayerOwnedLuxuryAmenities::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234f960
bool AdjustPlayerOwnedLuxuryAmenities::Apply(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects) const {
    player.ChangeExtraAmenitiesPerOwnedLuxuryResource(amount, effects);
    return true;
}

// Linux XP2 RVA 0x234f980
bool AdjustPlayerOwnedLuxuryAmenities::Remove(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects) const {
    player.ChangeExtraAmenitiesPerOwnedLuxuryResource(Simulation::ResourceModifiers::negate(amount), effects);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::ResourceModifiers {

namespace {
void change_free_extraction(GameCore::Player::Resources& player, Id resource, Id delta) {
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dcf10
bool GrantPlayerFreeResourceExtracted::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23dcfd0
bool GrantPlayerFreeResourceExtracted::Apply(GameCore::Player::Resources& player) const {
    Simulation::ResourceModifiers::change_free_extraction(player, resource, amount);
    return true;
}

// Linux XP2 RVA 0x23dd0a0
bool GrantPlayerFreeResourceExtracted::Remove(GameCore::Player::Resources& player) const {
    Simulation::ResourceModifiers::change_free_extraction(player, resource, Simulation::ResourceModifiers::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23dcb70
bool GrantFreeResourceExtracted::Initialize(const Simulation::ResourceModifiers::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    resource = args.resource_type;
    return true;
}

// Linux XP2 RVA 0x23dcc30
bool GrantFreeResourceExtracted::Apply(const GameCore::City::Instance& city, const Resolve& resolve) const {
    Simulation::ResourceModifiers::change_free_extraction(resolve(city.GetOwner()), resource, amount);
    return true;
}

// Linux XP2 RVA 0x23dcd10
bool GrantFreeResourceExtracted::Remove(const GameCore::City::Instance& city, const Resolve& resolve) const {
    Simulation::ResourceModifiers::change_free_extraction(resolve(city.GetOwner()), resource, Simulation::ResourceModifiers::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ce6f0
const char* AdjustCityExtraAccumulate::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION"; }

// Linux XP2 RVA 0x23ce700
void AdjustCityExtraAccumulate::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e94c0
void AdjustCityExtraAccumulate::Construct() {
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
    ::xp2::unimplemented(0x25e94c0);
}

// Linux XP2 RVA 0x23ce7d0
const char* AdjustCityExtraAccumulateForStrategicDiversity::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION_FOR_STRATEGIC_DIVERSITY"; }

// Linux XP2 RVA 0x23ce7e0
void AdjustCityExtraAccumulateForStrategicDiversity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e9a20
void AdjustCityExtraAccumulateForStrategicDiversity::Construct() {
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
    ::xp2::unimplemented(0x25e9a20);
}

// Linux XP2 RVA 0x23ce8b0
const char* AdjustCityExtraAccumulateSpecificResource::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION_SPECIFIC_RESOURCE"; }

// Linux XP2 RVA 0x23ce8c0
void AdjustCityExtraAccumulateSpecificResource::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e9f80
void AdjustCityExtraAccumulateSpecificResource::Construct() {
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
    ::xp2::unimplemented(0x25e9f80);
}

// Linux XP2 RVA 0x23ce9d0
const char* AdjustCityExtraAmenityForLuxuryDiversity::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_AMENITY_FOR_LUXURY_DIVERSITY"; }

// Linux XP2 RVA 0x23ce9e0
void AdjustCityExtraAmenityForLuxuryDiversity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25ea4e0
void AdjustCityExtraAmenityForLuxuryDiversity::Construct() {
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
    ::xp2::unimplemented(0x25ea4e0);
}

// Linux XP2 RVA 0x23a39a0
const char* AdjustCityResourceHarvestBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_RESOURCE_HARVEST_BONUS"; }

// Linux XP2 RVA 0x23a39b0
void AdjustCityResourceHarvestBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257ddb0
void AdjustCityResourceHarvestBonus::Construct() {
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
    ::xp2::unimplemented(0x257ddb0);
}

// Linux XP2 RVA 0x23d01c0
const char* AdjustExtraAccumaltionTerrainModifier::GetTypeName() { return "EFFECT_ADJUST_EXTRA_ACCUMALATION_TERRAIN"; }

// Linux XP2 RVA 0x23d01d0
void AdjustExtraAccumaltionTerrainModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f1ae0
void AdjustExtraAccumaltionTerrainModifier::Construct() {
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
    ::xp2::unimplemented(0x25f1ae0);
}

// Linux XP2 RVA 0x23d2b00
const char* AdjustPlayerBanResource::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_RESOURCE"; }

// Linux XP2 RVA 0x23d2b10
void AdjustPlayerBanResource::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25fbef0
void AdjustPlayerBanResource::Construct() {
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
    ::xp2::unimplemented(0x25fbef0);
}

// Linux XP2 RVA 0x234e880
const char* AdjustPlayerFreeResourceImport::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_RESOURCE_IMPORT"; }

// Linux XP2 RVA 0x234e890
void AdjustPlayerFreeResourceImport::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2495700
void AdjustPlayerFreeResourceImport::Construct() {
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
    ::xp2::unimplemented(0x2495700);
}

// Linux XP2 RVA 0x23d3a30
const char* AdjustPlayerFreeResourceImportExtraction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_RESOURCE_IMPORT_EXTRACTION"; }

// Linux XP2 RVA 0x23d3a40
void AdjustPlayerFreeResourceImportExtraction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25ffad0
void AdjustPlayerFreeResourceImportExtraction::Construct() {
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
    ::xp2::unimplemented(0x25ffad0);
}

// Linux XP2 RVA 0x234e9a0
const char* AdjustPlayerFullAccessOneStrategic::GetTypeName() { return "EFFECT_ADJUST_FULL_ACCESS_ONE_STRATEGIC"; }

// Linux XP2 RVA 0x234e9b0
void AdjustPlayerFullAccessOneStrategic::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Access")
        .ArgumentType("bool");
}

// XP2 pending 0x2495c60
void AdjustPlayerFullAccessOneStrategic::Construct() {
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
    ::xp2::unimplemented(0x2495c60);
}

// Linux XP2 RVA 0x23d3e20
const char* AdjustPlayerNoCapResource::GetTypeName() { return "EFFECT_ADJUST_PLAYER_NO_CAP_RESOURCE"; }

// Linux XP2 RVA 0x23d3e30
void AdjustPlayerNoCapResource::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2601050
void AdjustPlayerNoCapResource::Construct() {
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
    ::xp2::unimplemented(0x2601050);
}

// Linux XP2 RVA 0x234f7e0
const char* AdjustPlayerOwnedBonusResourceAmenities::GetTypeName() { return "EFFECT_ADJUST_OWNED_BONUS_RESOURCE_EXTRA_AMENITIES"; }

// Linux XP2 RVA 0x234f7f0
void AdjustPlayerOwnedBonusResourceAmenities::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2499dc0
void AdjustPlayerOwnedBonusResourceAmenities::Construct() {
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
    ::xp2::unimplemented(0x2499dc0);
}

// Linux XP2 RVA 0x234f8c0
const char* AdjustPlayerOwnedLuxuryAmenities::GetTypeName() { return "EFFECT_ADJUST_OWNED_LUXURY_EXTRA_AMENITIES"; }

// Linux XP2 RVA 0x234f8d0
void AdjustPlayerOwnedLuxuryAmenities::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249a320
void AdjustPlayerOwnedLuxuryAmenities::Construct() {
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
    ::xp2::unimplemented(0x249a320);
}

// Linux XP2 RVA 0x23d4140
const char* AdjustPlayerPreventHarvestResource::GetTypeName() { return "EFFECT_ADJUST_PLAYER_PREVENT_HARVEST_RESOURCE"; }

// Linux XP2 RVA 0x23d4150
void AdjustPlayerPreventHarvestResource::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2602070
void AdjustPlayerPreventHarvestResource::Construct() {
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
    ::xp2::unimplemented(0x2602070);
}

// Linux XP2 RVA 0x23d42f0
const char* AdjustPlayerResourceAccumulationModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RESOURCE_ACCUMULATION_MODIFIER"; }

// Linux XP2 RVA 0x23d4300
void AdjustPlayerResourceAccumulationModifier::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerResourceAccumulationModifier");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Game Effect for adjusting the number of extra resources extracted by a player each turn. If no resource type is specified, the modifier applies to all accumulative resources.");
    info.Argument("ResourceType")
        .Description("A boolean value indicating if the effect only pertains to the target player.")
        .ArgumentType("text")
        .DefaultValue("-1");
    info.Argument("Amount")
        .Description("Amount to adjust the extra accumulation modifier.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// XP2 pending 0x2602b60
void AdjustPlayerResourceAccumulationModifier::Construct() {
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
    ::xp2::unimplemented(0x2602b60);
}

// Linux XP2 RVA 0x23d4620
const char* AdjustPlayerResourceStockpileCap::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RESOURCE_STOCKPILE_CAP"; }

// Linux XP2 RVA 0x23d4630
void AdjustPlayerResourceStockpileCap::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26030c0
void AdjustPlayerResourceStockpileCap::Construct() {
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
    ::xp2::unimplemented(0x26030c0);
}

// Linux XP2 RVA 0x23dcb50
const char* GrantFreeResourceExtracted::GetTypeName() { return "EFFECT_GRANT_FREE_RESOURCE_EXTRACTED"; }

// Linux XP2 RVA 0x23dcb60
void GrantFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x261ea60
void GrantFreeResourceExtracted::Construct() {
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
    ::xp2::unimplemented(0x261ea60);
}

// Linux XP2 RVA 0x236aca0
const char* GrantFreeResourceFromUnitPlot::GetTypeName() { return "EFFECT_GRANT_FREE_RESOURCE_FROM_UNIT_PLOT"; }

// Linux XP2 RVA 0x236acb0
void GrantFreeResourceFromUnitPlot::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e6590
void GrantFreeResourceFromUnitPlot::Construct() {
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
    ::xp2::unimplemented(0x24e6590);
}

// Linux XP2 RVA 0x236ade0
const char* GrantFreeResourceInCity::GetTypeName() { return "EFFECT_GRANT_FREE_RESOURCE_IN_CITY"; }

// Linux XP2 RVA 0x236adf0
void GrantFreeResourceInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e6af0
void GrantFreeResourceInCity::Construct() {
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
    ::xp2::unimplemented(0x24e6af0);
}

// Linux XP2 RVA 0x236af20
const char* GrantFreeResourceVisibility::GetTypeName() { return "EFFECT_GRANT_FREE_RESOURCE_VISIBILITY"; }

// Linux XP2 RVA 0x236af30
void GrantFreeResourceVisibility::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e7050
void GrantFreeResourceVisibility::Construct() {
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
    ::xp2::unimplemented(0x24e7050);
}

// Linux XP2 RVA 0x23dcef0
const char* GrantPlayerFreeResourceExtracted::GetTypeName() { return "EFFECT_GRANT_PLAYER_FREE_RESOURCE_EXTRACTED"; }

// Linux XP2 RVA 0x23dcf00
void GrantPlayerFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x261f520
void GrantPlayerFreeResourceExtracted::Construct() {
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
    ::xp2::unimplemented(0x261f520);
}

} // namespace GameEffects::Effects

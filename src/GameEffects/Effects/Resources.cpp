#include "GameEffects/Effects/Resources.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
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

// Linux XP2 RVA 0x242b2f0
void Resources::ChangeExtraAmenityModifier(int delta) {
    // The simulator stores this resource contribution with the growth inputs.
    auto& bonus = parent->growth.amenities.extra_per_local_luxury;
    bonus = Simulation::FoundCity::add(bonus, delta);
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

using GameCore::ResourceTypes;

const GameCore::Definition::Resource_Consumption* consumption(const GameCore::Definition::Resource* row) {
    return row ? GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(row->GetTypeHash()) : nullptr;
}

void change_accumulation(GameCore::Player::Instance& player, ResourceTypes resource, Id delta) {
    if (resource != ResourceTypes{-1}) {
        player.EditResources()->ChangeExtraAccumulationModifier(int(resource), delta);
        return;
    }
    for (const auto& row : GameCore::Definitions::GetResourceDefinitions()) {
        const auto* rule = consumption(row.get());
        if (rule && rule->IsAccumulate())
            player.EditResources()->ChangeExtraAccumulationModifier(row->GetCollectionIndex(), delta);
    }
}

bool change_cap(GameCore::Player::Instance& player, ResourceTypes resource, Id delta) {
    if (!delta) return false;
    const auto& resources = GameCore::Definitions::GetResourceDefinitions();
    if (resource == ResourceTypes{-1}) {
        for (const auto& row : resources) {
            const auto* rule = consumption(row.get());
            if (rule && rule->GetStockpileCap() > 0)
                player.EditResources()->ChangeResourceStockpileCapModifier(row->GetCollectionIndex(), delta);
        }
    } else {
        const auto* rule = consumption(resources.At(unsigned(resource)));
        if (!rule || rule->GetStockpileCap() <= 0) return true;
        player.EditResources()->ChangeResourceStockpileCapModifier(int(resource), delta);
    }
    const auto& effects = player.active_upkeep()->resource_effects;
    if (effects.report_change) effects.report_change(int(resource));
    return true;
}

void change_free_extraction(GameCore::Player::Instance& player, ResourceTypes resource, Id delta) {
    if (resource != ResourceTypes{-1}) {
        player.EditResources()->ChangeFreeResourcesExtracted(int(resource), delta);
        return;
    }
    for (const auto& row : GameCore::Definitions::GetResourceDefinitions()) {
        const auto* rule = consumption(row.get());
        if (rule && rule->IsAccumulate())
            player.EditResources()->ChangeFreeResourcesExtracted(int(row->GetTypeHash()), delta);
    }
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
bool AdjustCityResourceHarvestBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a3a40
bool AdjustCityResourceHarvestBonus::Apply(CityReference city) {
    city->EditResources().ChangeHarvestBonusModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a3a60
bool AdjustCityResourceHarvestBonus::Remove(CityReference city) {
    city->EditResources().ChangeHarvestBonusModifier(Simulation::ResourceModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23ce710
bool AdjustCityExtraAccumulate::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23ce790
bool AdjustCityExtraAccumulate::Apply(CityReference city) {
    city->EditResources().ChangeExtraAccumulationModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23ce7b0
bool AdjustCityExtraAccumulate::Remove(CityReference city) {
    city->EditResources().ChangeExtraAccumulationModifier(Simulation::ResourceModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23ce7f0
bool AdjustCityExtraAccumulateForStrategicDiversity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23ce870
bool AdjustCityExtraAccumulateForStrategicDiversity::Apply(CityReference city) {
    city->EditResources().ChangeExtraAccumulationForStrategicDiversityModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23ce890
bool AdjustCityExtraAccumulateForStrategicDiversity::Remove(CityReference city) {
    city->EditResources().ChangeExtraAccumulationForStrategicDiversityModifier(Simulation::ResourceModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23ce8d0
bool AdjustCityExtraAccumulateSpecificResource::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_ResourceType = GameCore::ResourceTypes(args.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23ce990
bool AdjustCityExtraAccumulateSpecificResource::Apply(CityReference city) {
    city->EditResources().ChangeExtraAccumulationSpecificResourceModifier(int(m_ResourceType), m_Amount);
    return true;
}

// Linux XP2 RVA 0x23ce9b0
bool AdjustCityExtraAccumulateSpecificResource::Remove(CityReference city) {
    city->EditResources().ChangeExtraAccumulationSpecificResourceModifier(int(m_ResourceType), Simulation::ResourceModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23ce9f0
bool AdjustCityExtraAmenityForLuxuryDiversity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cea70
bool AdjustCityExtraAmenityForLuxuryDiversity::Apply(CityReference city) {
    city->EditResources().ChangeExtraAmenityModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cea90
bool AdjustCityExtraAmenityForLuxuryDiversity::Remove(CityReference city) {
    city->EditResources().ChangeExtraAmenityModifier(Simulation::ResourceModifiers::negate(m_Amount));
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
bool AdjustPlayerPreventHarvestResource::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bEnable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x23d41c0
bool AdjustPlayerPreventHarvestResource::Apply(PlayerReference player) {
    player->EditResources()->ChangePreventHarvestResource(m_bEnable ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d41f0
bool AdjustPlayerPreventHarvestResource::Remove(PlayerReference player) {
    player->EditResources()->ChangePreventHarvestResource(m_bEnable ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d43a0
bool AdjustPlayerResourceAccumulationModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iDelta = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eResourceType = GameCore::ResourceTypes(args.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d4460
bool AdjustPlayerResourceAccumulationModifier::Apply(PlayerReference player) {
    Simulation::ResourceModifiers::change_accumulation(*player, m_eResourceType, m_iDelta);
    return true;
}

// Linux XP2 RVA 0x23d4540
bool AdjustPlayerResourceAccumulationModifier::Remove(PlayerReference player) {
    Simulation::ResourceModifiers::change_accumulation(*player, m_eResourceType, Simulation::ResourceModifiers::negate(m_iDelta));
    return true;
}

// Linux XP2 RVA 0x23d4640
bool AdjustPlayerResourceStockpileCap::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eResource = GameCore::ResourceTypes(args.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d4700
bool AdjustPlayerResourceStockpileCap::Apply(PlayerReference player) {
    return Simulation::ResourceModifiers::change_cap(*player, m_eResource, m_iAmount);
}

// Linux XP2 RVA 0x23d4890
bool AdjustPlayerResourceStockpileCap::Remove(PlayerReference player) {
    return Simulation::ResourceModifiers::change_cap(*player, m_eResource, Simulation::ResourceModifiers::negate(m_iAmount));
}

// Linux XP2 RVA 0x23d3a50
bool AdjustPlayerFreeResourceImportExtraction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_ResourceType = GameCore::ResourceTypes(args.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d3b10
bool AdjustPlayerFreeResourceImportExtraction::Apply(PlayerReference player) {
    player->EditResources()->ChangeImportResourceExtracted(int(m_ResourceType), m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d3b30
bool AdjustPlayerFreeResourceImportExtraction::Remove(PlayerReference player) {
    player->EditResources()->ChangeImportResourceExtracted(int(m_ResourceType), Simulation::ResourceModifiers::negate(m_Amount));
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
bool AdjustPlayerFullAccessOneStrategic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Access = args.GetBooleanValue("Access", false);
    return true;
}

// Linux XP2 RVA 0x234ea30
bool AdjustPlayerFullAccessOneStrategic::Apply(PlayerReference player) {
    player->EditResources()->SetFullAccessOneStrategic(m_Access);
    return true;
}

// Linux XP2 RVA 0x234ea50
bool AdjustPlayerFullAccessOneStrategic::Remove(PlayerReference player) {
    player->EditResources()->SetFullAccessOneStrategic(!m_Access);
    return true;
}

// Linux XP2 RVA 0x234f800
bool AdjustPlayerOwnedBonusResourceAmenities::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234f880
bool AdjustPlayerOwnedBonusResourceAmenities::Apply(PlayerReference player) {
    player->EditResources()->ChangeExtraAmenitiesPerOwnedBonusResource(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234f8a0
bool AdjustPlayerOwnedBonusResourceAmenities::Remove(PlayerReference player) {
    player->EditResources()->ChangeExtraAmenitiesPerOwnedBonusResource(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234f8e0
bool AdjustPlayerOwnedLuxuryAmenities::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234f960
bool AdjustPlayerOwnedLuxuryAmenities::Apply(PlayerReference player) {
    player->EditResources()->ChangeExtraAmenitiesPerOwnedLuxuryResource(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234f980
bool AdjustPlayerOwnedLuxuryAmenities::Remove(PlayerReference player) {
    player->EditResources()->ChangeExtraAmenitiesPerOwnedLuxuryResource(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23dcf10
bool GrantPlayerFreeResourceExtracted::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_ResourceType = GameCore::ResourceTypes(args.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23dcfd0
bool GrantPlayerFreeResourceExtracted::Apply(PlayerReference player) {
    Simulation::ResourceModifiers::change_free_extraction(*player, m_ResourceType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dd0a0
bool GrantPlayerFreeResourceExtracted::Remove(PlayerReference player) {
    Simulation::ResourceModifiers::change_free_extraction(*player, m_ResourceType, Simulation::ResourceModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23dcb70
bool GrantFreeResourceExtracted::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_ResourceType = GameCore::ResourceTypes(args.GetDefinitionIndex(
        "ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23dcc30
bool GrantFreeResourceExtracted::Apply(CityReference city) {
    auto& player = GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes(city->GetOwner()));
    Simulation::ResourceModifiers::change_free_extraction(player, m_ResourceType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dcd10
bool GrantFreeResourceExtracted::Remove(CityReference city) {
    auto& player = GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes(city->GetOwner()));
    Simulation::ResourceModifiers::change_free_extraction(player, m_ResourceType, Simulation::ResourceModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23ce6f0
const char* AdjustCityExtraAccumulate::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION"; }

// Linux XP2 RVA 0x23ce700
void AdjustCityExtraAccumulate::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ce7d0
const char* AdjustCityExtraAccumulateForStrategicDiversity::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION_FOR_STRATEGIC_DIVERSITY"; }

// Linux XP2 RVA 0x23ce7e0
void AdjustCityExtraAccumulateForStrategicDiversity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ce8b0
const char* AdjustCityExtraAccumulateSpecificResource::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION_SPECIFIC_RESOURCE"; }

// Linux XP2 RVA 0x23ce8c0
void AdjustCityExtraAccumulateSpecificResource::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ce9d0
const char* AdjustCityExtraAmenityForLuxuryDiversity::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_AMENITY_FOR_LUXURY_DIVERSITY"; }

// Linux XP2 RVA 0x23ce9e0
void AdjustCityExtraAmenityForLuxuryDiversity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a39a0
const char* AdjustCityResourceHarvestBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_RESOURCE_HARVEST_BONUS"; }

// Linux XP2 RVA 0x23a39b0
void AdjustCityResourceHarvestBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x234e9a0
const char* AdjustPlayerFullAccessOneStrategic::GetTypeName() { return "EFFECT_ADJUST_FULL_ACCESS_ONE_STRATEGIC"; }

// Linux XP2 RVA 0x234e9b0
void AdjustPlayerFullAccessOneStrategic::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Access")
        .ArgumentType("bool");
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

// Linux XP2 RVA 0x234f8c0
const char* AdjustPlayerOwnedLuxuryAmenities::GetTypeName() { return "EFFECT_ADJUST_OWNED_LUXURY_EXTRA_AMENITIES"; }

// Linux XP2 RVA 0x234f8d0
void AdjustPlayerOwnedLuxuryAmenities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d4140
const char* AdjustPlayerPreventHarvestResource::GetTypeName() { return "EFFECT_ADJUST_PLAYER_PREVENT_HARVEST_RESOURCE"; }

// Linux XP2 RVA 0x23d4150
void AdjustPlayerPreventHarvestResource::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23d4620
const char* AdjustPlayerResourceStockpileCap::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RESOURCE_STOCKPILE_CAP"; }

// Linux XP2 RVA 0x23d4630
void AdjustPlayerResourceStockpileCap::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dcb50
const char* GrantFreeResourceExtracted::GetTypeName() { return "EFFECT_GRANT_FREE_RESOURCE_EXTRACTED"; }

// Linux XP2 RVA 0x23dcb60
void GrantFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo&) {}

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

} // namespace GameEffects::Effects

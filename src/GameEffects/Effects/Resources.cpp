#include "GameEffects/Effects/Resources.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/City/Founding.hpp"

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

} // namespace Simulation::ResourceModifiers

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24e6590
GrantFreeResourceFromUnitPlot::GrantFreeResourceFromUnitPlot() = default;

// Linux XP2 RVA 0x236acc0
bool GrantFreeResourceFromUnitPlot::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236ad40
bool GrantFreeResourceFromUnitPlot::Apply(UnitReference unit) {
    auto& player = GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes(unit->GetOwner()));
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;
    const auto& rules = map->GetImprovementYields();
    if (const auto* plot = unit->GetPlot(rules.map)) {
        const int resource = Simulation::GrowthPlots::GetResourceType(rules.plots.at(plot->index));
        const int visible = rules.GetVisibleResource(player.GetID(), resource);
        if (visible != -1)
            player.EditResources()->ChangeFreeResources(visible, m_Amount, player.active_upkeep()->resource_effects);
    }
    return false;
}

// Linux XP2 RVA 0x236adc0
bool GrantFreeResourceFromUnitPlot::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x236add0
bool GrantFreeResourceFromUnitPlot::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24e6af0
GrantFreeResourceInCity::GrantFreeResourceInCity() = default;

// Linux XP2 RVA 0x236ae00
bool GrantFreeResourceInCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_ResourceType = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x236aec0
bool GrantFreeResourceInCity::Apply(CityReference city) {
    auto& player = GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes(city->GetOwner()));
    player.EditResources()->ChangeFreeResources(int(m_ResourceType), m_Amount,
        player.active_upkeep()->resource_effects);
    return true;
}

// Linux XP2 RVA 0x236aef0
bool GrantFreeResourceInCity::Remove(CityReference city) {
    auto& player = GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes(city->GetOwner()));
    player.EditResources()->ChangeFreeResources(int(m_ResourceType), Simulation::ResourceModifiers::negate(m_Amount),
        player.active_upkeep()->resource_effects);
    return true;
}

// Linux XP2 RVA 0x24e7050
GrantFreeResourceVisibility::GrantFreeResourceVisibility() = default;

// Linux XP2 RVA 0x236af40
bool GrantFreeResourceVisibility::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ResourceType = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x236afb0
bool GrantFreeResourceVisibility::Apply(PlayerReference player) {
    auto* upkeep = player->active_upkeep();
    if (upkeep && upkeep->research_effects.resources)
        upkeep->research_effects.resources->SetFreeResourceVisibility(int(m_ResourceType));
    return false;
}

// Linux XP2 RVA 0x236afd0
bool GrantFreeResourceVisibility::Remove(PlayerReference) { return false; }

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

// Linux XP2 RVA 0x25f1ae0
AdjustExtraAccumaltionTerrainModifier::AdjustExtraAccumaltionTerrainModifier() = default;

// Linux XP2 RVA 0x23d01e0
bool AdjustExtraAccumaltionTerrainModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_TerrainType = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d02a0
bool AdjustExtraAccumaltionTerrainModifier::Apply(CityReference city) {
    city->EditResources().ChangeExtraAccumulationTerrainModifier(int(m_TerrainType), m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d02c0
bool AdjustExtraAccumaltionTerrainModifier::Remove(CityReference city) {
    city->EditResources().ChangeExtraAccumulationTerrainModifier(int(m_TerrainType), Simulation::ResourceModifiers::negate(m_Amount));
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

// Linux XP2 RVA 0x2495700
AdjustPlayerFreeResourceImport::AdjustPlayerFreeResourceImport() = default;

// Linux XP2 RVA 0x234e8a0
bool AdjustPlayerFreeResourceImport::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_ResourceType = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234e960
bool AdjustPlayerFreeResourceImport::Apply(PlayerReference player) {
    auto* upkeep = player->active_upkeep();
    if (!upkeep) return false;
    if (upkeep->deals) {
        auto& deals = *upkeep->deals;
        deals.manager.GetContext().players.at(deals.player).BeginImportResource(int(m_ResourceType), m_Amount);
    } else {
        player->EditResources()->ChangeResourceAmount(int(m_ResourceType), Simulation::ResourceOwnership::Imported,
            m_Amount, upkeep->resource_effects);
    }
    return true;
}

// Linux XP2 RVA 0x234e980
bool AdjustPlayerFreeResourceImport::Remove(PlayerReference player) {
    auto* upkeep = player->active_upkeep();
    if (!upkeep) return false;
    if (upkeep->deals) {
        auto& deals = *upkeep->deals;
        deals.manager.GetContext().players.at(deals.player).EndImportResource(int(m_ResourceType), m_Amount);
    } else {
        player->EditResources()->ChangeResourceAmount(int(m_ResourceType), Simulation::ResourceOwnership::Imported,
            Simulation::ResourceModifiers::negate(m_Amount), upkeep->resource_effects);
    }
    return true;
}

// Linux XP2 RVA 0x25fbef0
AdjustPlayerBanResource::AdjustPlayerBanResource() = default;

// Linux XP2 RVA 0x23d2b20
bool AdjustPlayerBanResource::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Resource = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d2b90
bool AdjustPlayerBanResource::Apply(PlayerReference player) {
    player->EditResources()->ChangeBannedResource(int(m_Resource), 1);
    return true;
}

// Linux XP2 RVA 0x23d2bb0
bool AdjustPlayerBanResource::Remove(PlayerReference player) {
    player->EditResources()->ChangeBannedResource(int(m_Resource), -1);
    return true;
}

// Linux XP2 RVA 0x2601050
AdjustPlayerNoCapResource::AdjustPlayerNoCapResource() = default;

// Linux XP2 RVA 0x23d3e40
bool AdjustPlayerNoCapResource::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Resource = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d3eb0
bool AdjustPlayerNoCapResource::Apply(PlayerReference player) {
    player->EditResources()->ChangeNoCapResource(int(m_Resource), 1);
    return true;
}

// Linux XP2 RVA 0x23d3ed0
bool AdjustPlayerNoCapResource::Remove(PlayerReference player) {
    player->EditResources()->ChangeNoCapResource(int(m_Resource), -1);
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

// Linux XP2 RVA 0x23d2b00
const char* AdjustPlayerBanResource::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_RESOURCE"; }

// Linux XP2 RVA 0x23d2b10
void AdjustPlayerBanResource::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234e880
const char* AdjustPlayerFreeResourceImport::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_RESOURCE_IMPORT"; }

// Linux XP2 RVA 0x234e890
void AdjustPlayerFreeResourceImport::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x236ade0
const char* GrantFreeResourceInCity::GetTypeName() { return "EFFECT_GRANT_FREE_RESOURCE_IN_CITY"; }

// Linux XP2 RVA 0x236adf0
void GrantFreeResourceInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236af20
const char* GrantFreeResourceVisibility::GetTypeName() { return "EFFECT_GRANT_FREE_RESOURCE_VISIBILITY"; }

// Linux XP2 RVA 0x236af30
void GrantFreeResourceVisibility::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dcef0
const char* GrantPlayerFreeResourceExtracted::GetTypeName() { return "EFFECT_GRANT_PLAYER_FREE_RESOURCE_EXTRACTED"; }

// Linux XP2 RVA 0x23dcf00
void GrantPlayerFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects

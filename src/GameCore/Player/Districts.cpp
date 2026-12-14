#include "GameCore/Player/Districts.hpp"

#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {
namespace {
using Id = std::int32_t;
using Hash = std::uint32_t;

void change(Id& value, Id delta) {
    value = static_cast<Id>(static_cast<Hash>(value) + delta);
}

void grant_envoys(initialization::Player& owner, Id tokens) {
    auto* influence = owner.EditInfluence();
    if (!influence) throw std::logic_error("district grant requires player influence");
    influence->ChangeTokensToGive(tokens, owner.active_upkeep()->observe_influence);
}
} // namespace

// Linux XP2 RVA 0x2ae2b90
void PlayerDistrictProduction::OnDistrictConstructed(DistrictWork* district, bool constructed) {
    if (!district || !sites) return;
    const auto& rules = sites->terrain.builder.yields;
    if (!district->GetPlot(rules.map)) return;
    const auto* def = district->GetDefinition(definitions);
    if (!def || district->GetOwner(rules) != GetPlayer().GetID() || def->internal || !constructed) return;

    CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(district->GetType(), district->EditCity(*sites));
    const Id type = district->GetType();
    score::Player stats;
    stats.zoning = this;
    if (stats.GetNumDistrictsOfType(type, false, true, true) > 1) return;

    if (district->IsSpecialty(*this)) {
        if (!GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(type) &&
            GetFreeBuildingWhenSpecialtyDistrictConstructed()) {
            auto* city = district->EditCity(*sites);
            const auto* buildings = city ? city->queue.effects.buildings : nullptr;
            Id cheapest = INT32_MAX, selected = -1;
            for (Id index : definitions[type].building_references) {
                if (!buildings || !buildings->player || Hash(index) >= buildings->definitions.size())
                    throw std::logic_error("district grant requires an ordered building catalog and owner");
                const auto& building = buildings->definitions[index];
                const Id cost = building.completion ? building.completion->definition_cost : building.rules.cost;
                if (cost >= cheapest) continue;
                // XP2 lowers the threshold even when the owner cannot construct the new minimum.
                cheapest = cost;
                if (buildings->player->CanEverConstruct(index)) selected = index;
            }
            if (selected != -1)
                city->queue.CreateBuilding(selected, district->GetPlot(rules.map)->index, 100, true, false);
        }
    } else if (!district->IsCityCenter(*sites) && GetEnvoysNonSpecialty() > 0) {
        grant_envoys(EditPlayer(), GetEnvoysNonSpecialty());
    }
    const Id specific = GetSpecificDistrictGrantEnvoys(district->GetType());
    if (specific > 0) grant_envoys(EditPlayer(), specific);
}

// Linux XP2 RVA 0x2ae2b00
void PlayerDistrictProduction::OnBuildingConstructed(found_city::Record* city, Id type, Id, bool constructed) {
    if (!city || city->GetOwner() != GetPlayer().GetID()) return;
    const auto* buildings = city->queue.effects.buildings;
    const auto catalog = buildings ? buildings->definitions :
        sites ? sites->terrain.builder.game.grants.game.GetSignals().buildings : std::span<const BuildingDefinition>{};
    // Find accepts collection indices and hashes. The latest equal hash comes first.
    const BuildingDefinition* entry = nullptr;
    if (Hash(type) < catalog.size()) entry = &catalog[type];
    else {
        const auto it = std::find_if(catalog.rbegin(), catalog.rend(),
            [type](const auto& row) { return row.rules.type_hash == Hash(type); });
        if (it == catalog.rend()) return;
        entry = &*it;
    }
    const Id prerequisite = entry->rules.prerequisite_district;
    if (Hash(prerequisite) >= definitions.size() || !definitions[prerequisite].present) return;
    const Id district = GetBuildDistrict(prerequisite);
    if (constructed) CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(district, city);
}

// Linux XP2 RVA 0x2ae1f90
void PlayerDistrictProduction::CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(
    Id type, found_city::Record* city) {
    if (type == -1 || !city) return;
    const auto row = std::ranges::find_if(ability_grants, [type](const auto& entry) { return entry.Matches(type); });
    if (row == ability_grants.end()) return;
    const auto grant = *row;
    const auto& effects = city->queue.effects;
    const auto* source = effects.units;
    if (!source || !source->creation) throw std::logic_error("district grant requires city training");
    auto& live = *source->creation;
    const stats::Training training{live.grants.techs, live.grants.civics,
                                   [source](Id unit) { return source->CanEverTrain(unit); }};
    const auto* stats = GetPlayer().GetStats();
    const Id unit = (stats ? *stats : live.stats).GetBestUnitOfPromotionClass(grant.promotion_class, training);
    if (unit == -1) return;
    const auto* district = effects.districts ? effects.districts->GetDistrict(type, false) : nullptr;
    if (!district) return;
    const auto location = district->GetLocation(effects.districts->world.map);
    auto* created = live.CreateUnit(source, effects.districts, unit, location, 0, true);
    if (created && grant.ability != -1) unit_upgrade::AddAbilityCount(live.grants, *created, grant.ability);
}

// Linux XP2 RVA 0x2ae2ff0
bool PlayerDistrictProduction::AbilityGrant::Matches(Id type) const {
    return district == type;
}

// Linux XP2 RVA 0x2ae1eb0
void PlayerDistrictProduction::AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
    Id ability, Id type, Id promotion_class) {
    ability_grants.push_back({ability, type, promotion_class});
}

// Linux XP2 RVA 0x2ae1f10
void PlayerDistrictProduction::RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(
    Id ability, Id type, Id promotion_class) {
    const auto row = std::ranges::find_if(ability_grants, [&](const auto& entry) {
        return entry.ability == ability && entry.district == type && entry.promotion_class == promotion_class;
    });
    if (row != ability_grants.end()) ability_grants.erase(row);
}

// Linux XP2 RVA 0x2ae43e0
initialization::Player& PlayerDistrictProduction::EditPlayer() {
    if (!owner) throw std::logic_error("missing district manager owner");
    return *owner;
}

// Linux XP2 RVA 0x2424460
void PlayerDistrictProduction::AddFreeBuildingWhenSpecialtyDistrictConstructed() {
    change(free_buildings, 1);
}

// Linux XP2 RVA 0x2424480
void PlayerDistrictProduction::RemoveFreeBuildingWhenSpecialtyDistrictConstructed() {
    change(free_buildings, -1);
}

// Linux XP2 RVA 0x2ae4830
bool PlayerDistrictProduction::GetFreeBuildingWhenSpecialtyDistrictConstructed() const {
    return free_buildings > 0;
}

// Linux XP2 RVA 0x24244b0
void PlayerDistrictProduction::ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(Id type, Id delta) {
    change(free_building_exceptions.at(type), delta);
}

// Linux XP2 RVA 0x2ae20b0
bool PlayerDistrictProduction::GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(Id type) const {
    return type != -1 && free_building_exceptions.at(type) > 0;
}

// Linux XP2 RVA 0x24243e0
void PlayerDistrictProduction::ChangeEnvoysNonSpecialty(Id delta) {
    change(non_specialty_envoys, delta);
}

// Linux XP2 RVA 0x2ae4840
Id PlayerDistrictProduction::GetEnvoysNonSpecialty() const {
    return non_specialty_envoys;
}

// Linux XP2 RVA 0x2424540
void PlayerDistrictProduction::ChangeSpecificDistrictGrantEnvoys(Id type, Id delta) {
    change(district_envoys.at(type), delta);
}

// Linux XP2 RVA 0x2ae20e0
Id PlayerDistrictProduction::GetSpecificDistrictGrantEnvoys(Id type) const {
    return type == -1 ? 0 : district_envoys.at(type);
}

} // namespace c6

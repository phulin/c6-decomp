#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/Score/Player.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {
namespace {
using Id = std::int32_t;
using Hash = std::uint32_t;

void change(Id& value, Id delta) {
    value = static_cast<Id>(static_cast<Hash>(value) + delta);
}

void grant_envoys(GameCore::Player::Instance& owner, Id tokens) {
    auto* influence = owner.EditInfluence();
    if (!influence) throw std::logic_error("district grant requires player influence");
    influence->ChangeTokensToGive(tokens, owner.active_upkeep()->observe_influence);
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae2b90
void Districts::OnDistrictConstructed(Simulation::DistrictWork* district, bool constructed) {
    if (!district || !sites) return;
    const auto& rules = sites->terrain.builder.yields;
    if (!district->GetPlot(rules.map)) return;
    const auto* def = district->GetDefinition(definitions);
    if (!def || district->GetOwner(rules) != GetPlayer().GetID() || def->internal || !constructed) return;

    CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(DistrictTypes{district->GetType()}, district->EditCity(*sites));
    const Simulation::Id type = district->GetType();
    Simulation::Score::Player stats;
    stats.zoning = this;
    if (stats.GetNumDistrictsOfType(type, false, true, true) > 1) return;

    if (district->IsSpecialty(*this)) {
        if (!GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(type) &&
            GetFreeBuildingWhenSpecialtyDistrictConstructed()) {
            auto* city = district->EditCity(*sites);
            const auto* buildings = city ? city->queue.effects.buildings : nullptr;
            Simulation::Id cheapest = INT32_MAX, selected = -1;
            for (Simulation::Id index : definitions[type].building_references) {
                if (!buildings || !buildings->player || Simulation::Hash(index) >= buildings->definitions.size())
                    throw std::logic_error("district grant requires an ordered building catalog and owner");
                const auto& building = buildings->definitions[index];
                const Simulation::Id cost = building.completion ? building.completion->definition_cost : building.rules.cost;
                if (cost >= cheapest) continue;
                // XP2 lowers the threshold even when the owner cannot construct the new minimum.
                cheapest = cost;
                if (buildings->player->CanEverConstruct(index)) selected = index;
            }
            if (selected != -1)
                city->queue.CreateBuilding(selected, district->GetPlot(rules.map)->index, 100, true, false);
        }
    } else if (!district->IsCityCenter(*sites) && GetEnvoysNonSpecialty() > 0) {
        Simulation::grant_envoys(EditPlayer(), GetEnvoysNonSpecialty());
    }
    const Simulation::Id specific = GetSpecificDistrictGrantEnvoys(district->GetType());
    if (specific > 0) Simulation::grant_envoys(EditPlayer(), specific);
}

// Linux XP2 RVA 0x2ae2b00
void Districts::OnBuildingConstructed(GameCore::City::Instance* city, Simulation::Id type, Simulation::Id, bool constructed) {
    if (!city || city->GetOwner() != GetPlayer().GetID()) return;
    const auto* buildings = city->queue.effects.buildings;
    const auto catalog = buildings ? buildings->definitions :
        sites ? sites->terrain.builder.game.grants.game.GetSignals().buildings : std::span<const Simulation::BuildingDefinition>{};
    // Find accepts collection indices and hashes. The latest equal hash comes first.
    const Simulation::BuildingDefinition* entry = nullptr;
    if (Simulation::Hash(type) < catalog.size()) entry = &catalog[type];
    else {
        const auto it = std::find_if(catalog.rbegin(), catalog.rend(),
            [type](const auto& row) { return row.rules.type_hash == Simulation::Hash(type); });
        if (it == catalog.rend()) return;
        entry = &*it;
    }
    const Simulation::Id prerequisite = entry->rules.prerequisite_district;
    if (Simulation::Hash(prerequisite) >= definitions.size() || !definitions[prerequisite].present) return;
    const Simulation::Id district = GetBuildDistrict(prerequisite);
    if (constructed) CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(DistrictTypes{district}, city);
}

// Linux XP2 RVA 0x2ae1f90
void Districts::CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(
    DistrictTypes type, GameCore::City::Instance* city) {
    if (type == DistrictTypes{-1} || !city) return;
    // Linux XP2 RVA 0x2ae2ff0
    const auto matches = [type](const DistrictAndBuildingsCreateUnitWithAbilityByClass& row) {
        return row.m_eDistrict == type;
    };
    const auto& grants = AbilityGrants();
    const auto row = std::ranges::find_if(grants, matches);
    if (row == grants.end()) return;
    const auto grant = *row;
    const auto& effects = city->queue.effects;
    const auto* source = effects.units;
    if (!source || !source->creation) throw std::logic_error("district grant requires city training");
    auto& live = *source->creation;
    const Simulation::Stats::Training training{live.grants.techs, live.grants.civics,
                                   [source](Simulation::Id unit) { return source->CanEverTrain(unit); }};
    const auto* stats = GetPlayer().GetStats();
    const Simulation::Id unit = (stats ? *stats : live.stats).GetBestUnitOfPromotionClass(int(grant.m_ePromotionClass), training);
    if (unit == -1) return;
    const auto* district = effects.districts ? effects.districts->GetDistrict(int(type), false) : nullptr;
    if (!district) return;
    const auto location = district->GetLocation(effects.districts->Yields().map);
    auto* created = live.CreateUnit(source, effects.districts, unit, location, 0, true);
    if (created && grant.m_eAbility != UnitAbilityTypes{-1})
        Simulation::UnitUpgrade::AddAbilityCount(live.grants, *created, int(grant.m_eAbility));
}

// Linux XP2 RVA 0x2ae43e0
Instance& Districts::EditPlayer() {
    if (owner.IsNULL()) throw std::logic_error("missing district manager owner");
    return *owner;
}

// Linux XP2 RVA 0x2424460
void Districts::AddFreeBuildingWhenSpecialtyDistrictConstructed() {
    Simulation::change(free_buildings, 1);
}

// Linux XP2 RVA 0x2424480
void Districts::RemoveFreeBuildingWhenSpecialtyDistrictConstructed() {
    Simulation::change(free_buildings, -1);
}

// Linux XP2 RVA 0x2ae4830
bool Districts::GetFreeBuildingWhenSpecialtyDistrictConstructed() const {
    return free_buildings > 0;
}

// Linux XP2 RVA 0x24244b0
void Districts::ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(Simulation::Id type, Simulation::Id delta) {
    Simulation::change(free_building_exceptions.at(type), delta);
}

// Linux XP2 RVA 0x2ae20b0
bool Districts::GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(Simulation::Id type) const {
    return type != -1 && free_building_exceptions.at(type) > 0;
}

// Linux XP2 RVA 0x24243e0
void Districts::ChangeEnvoysNonSpecialty(Simulation::Id delta) {
    Simulation::change(non_specialty_envoys, delta);
}

// Linux XP2 RVA 0x2ae4840
Simulation::Id Districts::GetEnvoysNonSpecialty() const {
    return non_specialty_envoys;
}

// Linux XP2 RVA 0x2424540
void Districts::ChangeSpecificDistrictGrantEnvoys(Simulation::Id type, Simulation::Id delta) {
    Simulation::change(district_envoys.at(type), delta);
}

// Linux XP2 RVA 0x2ae20e0
Simulation::Id Districts::GetSpecificDistrictGrantEnvoys(Simulation::Id type) const {
    return type == -1 ? 0 : district_envoys.at(type);
}

} // namespace GameCore::Player

#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <stdexcept>

namespace Simulation {
namespace {
using Int = std::int32_t;

Int add(Int a, Int b) noexcept { return Int(std::uint32_t(a) + std::uint32_t(b)); }
Int q8(Int value) noexcept { return Int(std::uint32_t(value) << 8); }

const GameCore::City::Instance* resolve(const GameCore::City::Placement& world, WorkerCityID key) {
    const auto player = world.players.find(key.owner);
    if (player == world.players.end()) return nullptr;
    return TeleportOperations::FindCity(player->second, key.id);
}
} // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x2871b60
void Combat::Initialize(Instance* city) {
    parent = city;
    // The attack allowance belongs to the city instance and is reset separately.
    outer_strength = inner_strength = ranged_modifier = hit_points_modifier = 0;
    siege_protection = false;
    anti_air = city_bonus = friendly_bonus = attack_range_modifier = 0;
}

// Linux XP2 RVA 0x28720e0
Instance& Combat::EditCity() {
    if (parent.IsNULL()) throw std::logic_error("City combat requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x28720f0
const Instance& Combat::GetCity() const {
    if (parent.IsNULL()) throw std::logic_error("City combat requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x2420270
void Combat::ChangeInnerDefenseStrengthModifier(Simulation::Int delta) noexcept {
    inner_strength = Simulation::add(inner_strength, delta);
}

// Linux XP2 RVA 0x2420290
void Combat::ChangeOuterDefenseStrengthModifier(Simulation::Int delta) noexcept {
    outer_strength = Simulation::add(outer_strength, delta);
}

// Linux XP2 RVA 0x2428440
void Combat::ChangeAntiAirDefenseBonus(Simulation::Int delta) noexcept {
    anti_air = Simulation::add(anti_air, delta);
}

// Linux XP2 RVA 0x2428520
void Combat::ChangeCityCombatBonus(Simulation::Int delta) noexcept {
    city_bonus = Simulation::add(city_bonus, delta);
}

// Linux XP2 RVA 0x242b330
void Combat::ChangeCityFriendlyCombatBonus(Simulation::Int delta) noexcept {
    friendly_bonus = Simulation::add(friendly_bonus, delta);
}

// Linux XP2 RVA 0x242b690
void Combat::ChangeAttackRangeModifier(Simulation::Int delta) noexcept {
    attack_range_modifier = Simulation::add(attack_range_modifier, delta);
}

// Linux XP2 RVA 0x2921a70
Simulation::Int Combat::GetOuterDefenseStrengthModifier() const noexcept { return outer_strength; }

// Linux XP2 RVA 0x2921aa0
Simulation::Int Combat::GetInnerDefenseStrengthModifier() const noexcept { return inner_strength; }

// Linux XP2 RVA 0x2921ac0
bool Combat::HasSiegeProtection() const noexcept { return siege_protection; }

// Linux XP2 RVA 0x2921b00
Simulation::Int Combat::GetAttackRangeModifier() const noexcept { return attack_range_modifier; }

// Linux XP2 RVA 0x2be23a0
Simulation::Int Combat::GetAntiAirDefenseBonus() const noexcept { return anti_air; }

// Linux XP2 RVA 0x2be23f0
Simulation::Int Combat::GetCityCombatBonus() const noexcept { return city_bonus; }

// Linux XP2 RVA 0x2be2430
Simulation::Int Combat::GetCityFriendlyCombatBonus() const noexcept { return friendly_bonus; }

// Linux XP2 RVA 0x2871fe0
void Combat::SetSiegeProtection(bool value) {
    siege_protection = value;
    // The simulation stores center siege state in the game's unit manager.
    auto* world = EditCity().EditDistricts().world;
    auto* game = world ? world->grants.game.components : nullptr;
    auto* manager = game ? GameCore::Unit::Manager::Edit(*game) : nullptr;
    if (!manager || &manager->world != world) throw std::logic_error("Missing city siege manager");
    const auto location = GetCity().GetLocation();
    auto& center = manager->districts.at(world->grants.game.map->GetPlotIndex(location));
    manager->SetSiegeStatus(center, manager->IsBesieged(center, location));
}

} // namespace GameCore::City

namespace Simulation {

namespace Combat {

const GameCore::City::Instance* CityCombatPlots::WorkingCity() const {
    const auto* plot = world.grants.game.map->GetPlot(defender);
    return plot ? resolve(world, GrowthPlots::GetWorkingCity(world.GetCityAttributes(*plot))) : nullptr;
}

const GameCore::City::Instance* CityCombatPlots::OwningCity() const {
    const auto* plot = world.grants.game.map->GetPlot(target);
    if (!plot) return nullptr;
    const auto& tile = world.GetCityAttributes(*plot);
    return tile.purchased ? resolve(world, {tile.GetPlayer(), tile.purchased->id}) : nullptr;
}

// Linux XP2 RVA 0x2bdbed0
Int GetCityCombatBonus(const MeleeUnit& unit, const MeleeContext& context) {
    if (unit.religious_strength > 0 || !context.has_defender_plot || !context.cities) return 0;
    const auto* city = context.cities->WorkingCity();
    if (!city || city->GetOwner() != unit.owner) return 0;
    return q8(city->GetCombat().GetCityCombatBonus());
}

// Linux XP2 RVA 0x2bdc590
Int GetCityFriendlyCombatBonus(const MeleeUnit& unit, const MeleeContext& context) {
    if (unit.religious_strength > 0 || !context.has_defender_plot || !context.cities) return 0;
    const auto& plots = *context.cities;
    const auto* city = plots.WorkingCity();
    if (!city) return 0;
    const auto owner = city->GetOwner();
    const auto suzerain = plots.suzerain(owner);
    if (owner != unit.owner && !plots.teams_friendly(owner, unit.owner) && suzerain != unit.owner)
        return 0;
    return q8(city->GetCombat().GetCityFriendlyCombatBonus());
}

} // namespace Combat

}

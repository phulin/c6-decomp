#pragma once

#include <optional>
#include <set>
#include <string>
#include <vector>

// One choice a player must make, with the legal answers and what the player can
// see. It says nothing about GameCore, so a policy can be tested on its own.
namespace Policies {

// Unset when the game does not tell the policy.
using Number = std::optional<double>;

struct City {
    Number id, x, y;
    Number population, housing, amenities, production, science, power_shortfall, unimproved_worked_tiles;
    bool border = false, under_siege = false;
    std::set<std::string> buildings;
};

struct Unit {
    Number id;
    std::string type, role;
    Number health, max_health;
    bool alive = true, is_on_map = true;
};

struct Player {
    Number city_count, treasury, gold_per_turn, faith, favor, amenities, trade_routes_available;
    Number threat, enemy_strength, military_strength;
    bool at_war = false, exoplanet_launched = false;
};

struct Observation {
    Number turn, expansion_sites;
    Player player;
    std::set<std::string> known_technologies;
    std::optional<std::vector<City>> cities;
    std::optional<std::vector<Unit>> units;
};

// Every field but the name is optional. `name` is a type name or an action.
struct Option {
    std::string name;
    Number actor, value, x, y, origin_x, origin_y, city_id;

    // What it costs and where.
    std::string currency;
    Number gold_cost, faith_cost, favor_cost, production_turns, turns_to_complete, adjacency;
    Number city_owner, source_city_id, target_hash;

    // Who or what it concerns.
    std::string government_name, current_government_name, governor_name, person_class, resolution_name;
    Number anarchy_turns;

    // What it brings.
    Number food, production, gold, science, space_production;
    Number food_yield, production_yield, food_gain, production_gain, science_gain, food_surplus;
    Number science_bonus, production_bonus, loyalty_gain, loyalty_per_turn, gold_received, gold_per_turn_received;
    bool fresh_water = false, goody_hut = false, connects_resource = false, powers_spaceport = false;
    bool boosted = false, starvation = false, blocks_own_victory = false;
    bool reciprocal = false, new_luxury = false, needed_resource = false, strategic_resource_given = false;

    // Danger and combat.
    Number threat, damage_dealt, damage_taken, target_health, unrevealed_neighbors;
    Number origin_distance, destination_distance;
    bool captures_city = false, defends_city = false, escorts_settler = false, retreats = false;
    bool heals_unit = false, protects_spaceport = false, steals_technology = false;
};

struct Decision {
    std::string kind;
    int owner = 0;
    std::vector<Option> options;
    // An answer chosen at random, for a policy with no preference.
    std::size_t random = 0;
    Observation observation;
};

struct Answer {
    std::size_t option;
    std::string reason;
};

// Answers one player's decisions. It can remember earlier ones.
class Policy {
public:
    virtual ~Policy() = default;
    virtual Answer Choose(const Decision& decision) = 0;
};

// The option's name in capitals, without the prefix of a unit order.
std::string PlainName(const Option& option);

} // namespace Policies

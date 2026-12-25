// Reads decisions from compare.py and writes each answer. A line holds a name
// and perhaps a value, split by a tab. "decision" starts a decision; "city",
// "unit" and "option" start a list entry; "choose" asks for the answer.
#include <cstdio>
#include <functional>
#include <iostream>
#include <memory>
#include <unordered_map>

#include "policies/Science.hpp"
#include "policies/Simple.hpp"

namespace {

using namespace Policies;
template<class T> using Fields = std::unordered_map<std::string, std::function<void(T&, const std::string&)>>;

template<class T> std::function<void(T&, const std::string&)> Set(Number T::*field) {
    return [field](T& object, const std::string& value) { object.*field = std::stod(value); };
}
template<class T> std::function<void(T&, const std::string&)> Set(bool T::*field) {
    return [field](T& object, const std::string& value) { object.*field = value == "1"; };
}
template<class T> std::function<void(T&, const std::string&)> Set(std::string T::*field) {
    return [field](T& object, const std::string& value) { object.*field = value; };
}
template<class T> std::function<void(T&, const std::string&)> Set(std::set<std::string> T::*field) {
    return [field](T& object, const std::string& value) { (object.*field).insert(value); };
}

#define FIELD(TYPE, name) {#name, Set(&TYPE::name)}

const Fields<City> CITY = {
    FIELD(City, id), FIELD(City, x), FIELD(City, y), FIELD(City, population), FIELD(City, housing), FIELD(City, amenities),
    FIELD(City, production), FIELD(City, science), FIELD(City, power_shortfall), FIELD(City, unimproved_worked_tiles),
    FIELD(City, border), FIELD(City, under_siege), FIELD(City, buildings),
};
const Fields<Unit> UNIT = {
    FIELD(Unit, id), FIELD(Unit, type), FIELD(Unit, role), FIELD(Unit, health), FIELD(Unit, max_health), FIELD(Unit, alive),
    FIELD(Unit, is_on_map),
};
const Fields<Player> PLAYER = {
    FIELD(Player, city_count), FIELD(Player, treasury), FIELD(Player, gold_per_turn), FIELD(Player, faith), FIELD(Player, favor),
    FIELD(Player, amenities), FIELD(Player, trade_routes_available), FIELD(Player, threat), FIELD(Player, enemy_strength),
    FIELD(Player, military_strength), FIELD(Player, at_war), FIELD(Player, exoplanet_launched),
};
const Fields<Observation> WORLD = {
    FIELD(Observation, turn), FIELD(Observation, expansion_sites), FIELD(Observation, known_technologies),
};
const Fields<Option> OPTION = {
    FIELD(Option, name), FIELD(Option, actor), FIELD(Option, value), FIELD(Option, x), FIELD(Option, y),
    FIELD(Option, origin_x), FIELD(Option, origin_y), FIELD(Option, city_id), FIELD(Option, currency),
    FIELD(Option, gold_cost), FIELD(Option, faith_cost), FIELD(Option, favor_cost), FIELD(Option, production_turns),
    FIELD(Option, turns_to_complete), FIELD(Option, adjacency), FIELD(Option, city_owner), FIELD(Option, source_city_id),
    FIELD(Option, target_hash), FIELD(Option, government_name), FIELD(Option, current_government_name),
    FIELD(Option, governor_name), FIELD(Option, person_class), FIELD(Option, resolution_name), FIELD(Option, anarchy_turns),
    FIELD(Option, food), FIELD(Option, production), FIELD(Option, gold), FIELD(Option, science),
    FIELD(Option, space_production), FIELD(Option, food_yield), FIELD(Option, production_yield), FIELD(Option, food_gain),
    FIELD(Option, production_gain), FIELD(Option, science_gain), FIELD(Option, food_surplus), FIELD(Option, science_bonus),
    FIELD(Option, production_bonus), FIELD(Option, loyalty_gain), FIELD(Option, loyalty_per_turn),
    FIELD(Option, gold_received), FIELD(Option, gold_per_turn_received), FIELD(Option, fresh_water),
    FIELD(Option, goody_hut), FIELD(Option, connects_resource), FIELD(Option, powers_spaceport), FIELD(Option, boosted),
    FIELD(Option, starvation), FIELD(Option, blocks_own_victory), FIELD(Option, reciprocal), FIELD(Option, new_luxury),
    FIELD(Option, needed_resource), FIELD(Option, strategic_resource_given), FIELD(Option, threat),
    FIELD(Option, damage_dealt), FIELD(Option, damage_taken), FIELD(Option, target_health),
    FIELD(Option, unrevealed_neighbors), FIELD(Option, origin_distance), FIELD(Option, destination_distance),
    FIELD(Option, captures_city), FIELD(Option, defends_city), FIELD(Option, escorts_settler), FIELD(Option, retreats),
    FIELD(Option, heals_unit), FIELD(Option, protects_spaceport), FIELD(Option, steals_technology),
};

template<class T>
void Names(const char* title, const Fields<T>& fields) {
    std::cout << title;
    for (const auto& field : fields) std::cout << ' ' << field.first;
    std::cout << '\n';
}

std::unique_ptr<Policy> Make(const std::string& name) {
    if (name == "science") return std::make_unique<Science>();
    if (name == "peaceful") return std::make_unique<Peaceful>();
    if (name == "settle") return std::make_unique<Settle>();
    if (name == "random") return std::make_unique<Random>();
    throw std::invalid_argument("unknown policy " + name);
}

} // namespace

int main(int argc, char** argv) {
    if (argc != 2) return std::fprintf(stderr, "usage: replay POLICY, or replay fields\n"), 2;
    if (std::string(argv[1]) == "fields") {
        Names("city", CITY), Names("unit", UNIT), Names("player", PLAYER), Names("world", WORLD), Names("option", OPTION);
        return 0;
    }
    std::ios::sync_with_stdio(false);
    std::map<int, std::unique_ptr<Policy>> policies; // one for each player
    Decision decision;
    enum { NONE, AT_CITY, AT_UNIT, AT_PLAYER, AT_WORLD, AT_OPTION } at = NONE;
    for (std::string line; std::getline(std::cin, line);) {
        const auto tab = line.find('\t');
        const std::string name = line.substr(0, tab), value = tab == std::string::npos ? "" : line.substr(tab + 1);
        Observation& world = decision.observation;
        if (tab == std::string::npos) {
            if (name == "decision") decision = {}, at = NONE;
            else if (name == "player") at = AT_PLAYER;
            else if (name == "world") at = AT_WORLD;
            else if (name == "cities") world.cities.emplace();
            else if (name == "units") world.units.emplace();
            else if (name == "city") world.cities->emplace_back(), at = AT_CITY;
            else if (name == "unit") world.units->emplace_back(), at = AT_UNIT;
            else if (name == "option") decision.options.emplace_back(), at = AT_OPTION;
            else if (name == "choose") {
                auto& policy = policies[decision.owner];
                if (!policy) policy = Make(argv[1]);
                const Answer answer = policy->Choose(decision);
                std::cout << answer.option + 1 << '\t' << answer.reason << '\n';
            } else throw std::invalid_argument(line);
        } else if (at == NONE) {
            if (name == "kind") decision.kind = value;
            else if (name == "owner") decision.owner = std::stoi(value);
            else if (name == "random") decision.random = std::stoul(value) - 1;
            else throw std::invalid_argument(line);
        } else if (at == AT_CITY) CITY.at(name)(world.cities->back(), value);
        else if (at == AT_UNIT) UNIT.at(name)(world.units->back(), value);
        else if (at == AT_PLAYER) PLAYER.at(name)(world.player, value);
        else if (at == AT_WORLD) WORLD.at(name)(world, value);
        else OPTION.at(name)(decision.options.back(), value);
    }
}

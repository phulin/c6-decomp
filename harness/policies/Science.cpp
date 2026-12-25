#include "Science.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <stdexcept>
#include <unordered_map>

namespace Policies {
namespace {

using Scores = std::unordered_map<std::string, double>;

constexpr std::size_t TRAIL_LENGTH = 32;

// The first is worth most.
Scores Ranked(std::initializer_list<const char*> names) {
    Scores scores;
    double score = 200;
    for (const char* name : names) scores[name] = score -= 2;
    return scores;
}

const Scores RESEARCH = Ranked({
    "TECH_POTTERY", "TECH_MINING", "TECH_WRITING", "TECH_ANIMAL_HUSBANDRY", "TECH_ARCHERY", "TECH_CURRENCY",
    "TECH_IRRIGATION", "TECH_THE_WHEEL", "TECH_MASONRY", "TECH_BRONZE_WORKING", "TECH_APPRENTICESHIP",
    "TECH_EDUCATION", "TECH_MACHINERY", "TECH_CONSTRUCTION", "TECH_ENGINEERING", "TECH_MATHEMATICS",
    "TECH_CELESTIAL_NAVIGATION", "TECH_SHIPBUILDING", "TECH_MILITARY_ENGINEERING", "TECH_CASTLES", "TECH_BANKING",
    "TECH_PRINTING", "TECH_INDUSTRIALIZATION", "TECH_SCIENTIFIC_THEORY", "TECH_CHEMISTRY", "TECH_STEAM_POWER",
    "TECH_ELECTRICITY", "TECH_REPLACEABLE_PARTS", "TECH_RADIO", "TECH_FLIGHT", "TECH_ADVANCED_FLIGHT",
    "TECH_COMBUSTION", "TECH_ROCKETRY", "TECH_SATELLITES", "TECH_NUCLEAR_FUSION", "TECH_NANOTECHNOLOGY",
    "TECH_SMART_MATERIALS", "TECH_OFFWORLD_MISSION",
});

const Scores CIVICS = Ranked({
    "CIVIC_CODE_OF_LAWS", "CIVIC_FOREIGN_TRADE", "CIVIC_CRAFTSMANSHIP", "CIVIC_EARLY_EMPIRE", "CIVIC_STATE_WORKFORCE",
    "CIVIC_POLITICAL_PHILOSOPHY", "CIVIC_RECORDED_HISTORY", "CIVIC_DEFENSIVE_TACTICS", "CIVIC_FEUDALISM",
    "CIVIC_CIVIL_SERVICE", "CIVIC_GUILDS", "CIVIC_EXPLORATION", "CIVIC_HUMANISM", "CIVIC_THE_ENLIGHTENMENT",
    "CIVIC_CIVIL_ENGINEERING", "CIVIC_URBANIZATION", "CIVIC_NATIONALISM", "CIVIC_IDEOLOGY", "CIVIC_SUFFRAGE",
    "CIVIC_COLD_WAR", "CIVIC_SPACE_RACE", "CIVIC_GLOBALIZATION", "CIVIC_NEAR_FUTURE_GOVERNANCE", "CIVIC_FUTURE_CIVIC",
});

const Scores SPACE_PROJECTS = {
    {"PROJECT_LAUNCH_EARTH_SATELLITE", 1200}, {"PROJECT_LAUNCH_MOON_LANDING", 1250},
    {"PROJECT_LAUNCH_MARS_BASE", 1300}, {"PROJECT_LAUNCH_EXOPLANET_EXPEDITION", 1400},
    {"PROJECT_ORBITAL_LASER", 1350}, {"PROJECT_TERRESTRIAL_LASER", 1350},
};

const Scores GOVERNMENTS = {
    {"GOVERNMENT_CLASSICAL_REPUBLIC", 100}, {"GOVERNMENT_MERCHANT_REPUBLIC", 180},
    {"GOVERNMENT_DEMOCRACY", 250}, {"GOVERNMENT_SYNTHETIC_TECHNOCRACY", 350},
};

const Scores POLICY_CARDS = {
    {"POLICY_URBAN_PLANNING", 80}, {"POLICY_DISCIPLINE", 50}, {"POLICY_COLONIZATION", 110},
    {"POLICY_NATURAL_PHILOSOPHY", 160}, {"POLICY_RATIONALISM", 200}, {"POLICY_FIVE_YEAR_PLAN", 220},
    {"POLICY_INTERNATIONAL_SPACE_AGENCY", 300}, {"POLICY_INTEGRATED_SPACE_CELL", 310}, {"POLICY_SERFDOM", 120},
    {"POLICY_PUBLIC_WORKS", 150}, {"POLICY_PROFESSIONAL_ARMY", 70},
};

const Scores GOVERNORS = {
    {"GOVERNOR_THE_EDUCATOR", 180}, {"GOVERNOR_THE_RESOURCE_MANAGER", 160}, {"GOVERNOR_THE_BUILDER", 130},
    {"GOVERNOR_THE_DEFENDER", 50}, {"GOVERNOR_PROMOTION_EDUCATOR_RESEARCHER", 260},
    {"GOVERNOR_PROMOTION_EDUCATOR_CONNOISSEUR", 205}, {"GOVERNOR_PROMOTION_EDUCATOR_GRANTS", 220},
    {"GOVERNOR_PROMOTION_EDUCATOR_SPACE_INITIATIVE", 140}, {"GOVERNOR_PROMOTION_RESOURCE_MANAGER_INDUSTRIALIST", 230},
    {"GOVERNOR_PROMOTION_RESOURCE_MANAGER_VERTICAL_INTEGRATION", 240},
    {"GOVERNOR_PROMOTION_RESOURCE_MANAGER_SURPLUS_LOGISTICS", 180}, {"GOVERNOR_PROMOTION_RESOURCE_MANAGER_EXPEDITION", 190},
};

const Scores COMMEMORATIONS = {
    {"COMMEMORATION_SCIENTIFIC", 150}, {"COMMEMORATION_INFRASTRUCTURE", 100}, {"COMMEMORATION_INDUSTRIAL", 170},
    {"COMMEMORATION_AERONAUTICAL", 200}, {"COMMEMORATION_ECONOMIC", 90},
};

const Scores BELIEFS = {
    {"BELIEF_DIVINE_SPARK", 100}, {"BELIEF_RELIGIOUS_SETTLEMENTS", 130}, {"BELIEF_FERTILITY_RITES", 70},
};

const std::set<std::string> ARMY = {
    "UNIT_SLINGER", "UNIT_ARCHER", "UNIT_CROSSBOWMAN", "UNIT_FIELD_CANNON", "UNIT_WARRIOR", "UNIT_SWORDSMAN",
    "UNIT_MAN_AT_ARMS", "UNIT_MUSKETMAN", "UNIT_INFANTRY", "UNIT_MECHANIZED_INFANTRY", "UNIT_BOMBARD", "UNIT_ARTILLERY",
    "UNIT_ANTI_AIR_GUN", "UNIT_FIGHTER", "UNIT_JET_FIGHTER", "UNIT_TANK", "UNIT_MODERN_ARMOR",
};

double Score(const Scores& scores, const std::string& name) {
    const auto found = scores.find(name);
    return found == scores.end() ? 0 : found->second;
}

bool OneOf(const std::string& name, std::initializer_list<const char*> names) {
    return std::any_of(names.begin(), names.end(), [&](const char* other) { return name == other; });
}

bool StartsWith(const std::string& name, const char* start) { return name.rfind(start, 0) == 0; }

std::string Place(Number x, Number y) {
    const auto text = [](Number n) { return n ? std::to_string(static_cast<long>(*n)) : std::string("nil"); };
    return text(x) + "," + text(y);
}

template<class Map>
const typename Map::mapped_type* Look(const Map& map, Number key) {
    if (!key) return nullptr;
    const auto found = map.find(*key);
    return found == map.end() ? nullptr : &found->second;
}

// What the policy makes of the world. Each part is worked out when first asked
// for, and the reason it gives names only the parts it used.
class Situation {
public:
    Situation(const Decision& decision, const Science::Memory& memory)
        : world(decision.observation), player(world.player), m_memory(memory) {
        if (!world.cities) return;
        for (const City& city : *world.cities) {
            if (city.id) m_by_id[*city.id] = &city;
            if (city.x && city.y) m_by_place[Place(city.x, city.y)] = &city;
            if (!strongest || city.production.value_or(0) > strongest->production.value_or(0)) strongest = &city;
        }
    }

    double Cities() const {
        if (player.city_count) return *player.city_count;
        return world.cities ? static_cast<double>(world.cities->size()) : m_memory.founded;
    }

    double Threat() {
        if (threat) return *threat;
        double result = player.threat.value_or(0);
        if (player.enemy_strength && player.military_strength)
            result = std::max(result, std::clamp(*player.enemy_strength / std::max(1.0, *player.military_strength) - 0.5, 0.0, 2.0));
        if (player.at_war) result = std::max(result, 0.8);
        threat = result;
        return result;
    }

    const std::string& Phase() {
        if (!phase) {
            if (player.exoplanet_launched) phase = "accelerate";
            else if (world.known_technologies.count("TECH_ROCKETRY")) phase = "space";
            else if (Cities() >= 6 || (world.turn && *world.turn >= 110)) phase = "develop";
            else phase = "expand";
        }
        return *phase;
    }

    const City& CityById(Number id) const {
        const auto* found = Look(m_by_id, id);
        return found ? **found : m_no_city;
    }
    const City& CityAt(Number id, Number x, Number y) const {
        if (const auto* found = Look(m_by_id, id)) return **found;
        const auto found = m_by_place.find(Place(x, y));
        return found == m_by_place.end() ? m_no_city : *found->second;
    }

    const Unit& UnitById(Number id) const {
        // The last of any that share a number.
        if (id && world.units)
            for (auto unit = world.units->rbegin(); unit != world.units->rend(); ++unit)
                if (unit->id == id) return *unit;
        return m_no_unit;
    }

    // Counts units in play, or takes the other figure if units are unknown.
    template<class Test>
    double Units(Test test, double otherwise) const {
        if (!world.units) return otherwise;
        return static_cast<double>(std::count_if(world.units->begin(), world.units->end(),
            [&](const Unit& unit) { return unit.alive && unit.is_on_map && test(unit); }));
    }

    const Observation& world;
    const Player& player;
    const City* strongest = nullptr;
    std::optional<std::string> phase;
    Number threat;

private:
    const Science::Memory& m_memory;
    std::map<double, const City*> m_by_id;
    std::map<std::string, const City*> m_by_place;
    const City m_no_city;
    const Unit m_no_unit;
};

std::string CityKey(const Option& option) {
    return option.city_id ? "city " + std::to_string(static_cast<long>(*option.city_id)) : Place(option.x, option.y);
}

double Production(const Option& option, Situation& s, const Science::Memory& memory) {
    const std::string n = PlainName(option);
    const City& city = s.CityAt(option.city_id, option.x, option.y);
    const bool space = SPACE_PROJECTS.count(n) != 0, soldier = ARMY.count(n) != 0;
    const auto ordered = [&] {
        const auto orders = memory.orders.find(CityKey(option));
        if (orders == memory.orders.end()) return 0.0;
        const auto found = orders->second.find(n);
        return found == orders->second.end() ? 0.0 : found->second;
    };
    const auto owned = [&](const char* type, double otherwise) {
        return s.Units([&](const Unit& unit) { return unit.type == type; }, otherwise);
    };
    const double adjacency = option.adjacency.value_or(0);

    double score = -40;
    if (space) {
        score = Score(SPACE_PROJECTS, n);
        if (OneOf(n, {"PROJECT_ORBITAL_LASER", "PROJECT_TERRESTRIAL_LASER"}) && !s.player.exoplanet_launched) score = -100;
    } else if (n == "DISTRICT_SPACEPORT") {
        score = s.Phase() == "space" ? 650 : 40;
        if (s.strongest && city.id && city.id != s.strongest->id) score -= 220;
    } else if (n == "DISTRICT_CAMPUS") {
        score = 200 + adjacency * 18;
    } else if (n == "BUILDING_LIBRARY") {
        score = 190;
    } else if (n == "BUILDING_UNIVERSITY") {
        score = 245;
    } else if (n == "BUILDING_RESEARCH_LAB") {
        score = 285;
    } else if (n == "DISTRICT_INDUSTRIAL_ZONE") {
        score = 155 + adjacency * 12;
    } else if (n == "BUILDING_WORKSHOP") {
        score = 140;
    } else if (n == "BUILDING_FACTORY") {
        score = 210;
    } else if (OneOf(n, {"BUILDING_COAL_POWER_PLANT", "BUILDING_OIL_POWER_PLANT", "BUILDING_NUCLEAR_POWER_PLANT"})) {
        score = city.power_shortfall.value_or(0) > 0 ? 245 : 100;
    } else if (n == "UNIT_SETTLER") {
        const double settlers = owned("UNIT_SETTLER", std::max(0, memory.settlers_ordered - std::max(0, memory.founded - 1)));
        score = s.Phase() == "expand" ? 170 : 10;
        score = score - settlers * 110 - s.Threat() * 230;
        if (s.world.expansion_sites && *s.world.expansion_sites <= 0) score = -200;
        if (city.population.value_or(3) < 3) score -= 100;
        if (s.Cities() >= 8) score = -150;
        if (s.player.amenities && *s.player.amenities < -2) score -= 100;
    } else if (n == "UNIT_SCOUT") {
        score = 130 - owned("UNIT_SCOUT", ordered()) * 150;
        if (s.Phase() != "expand") score -= 140;
    } else if (n == "UNIT_BUILDER") {
        score = 100 + std::min(100.0, city.unimproved_worked_tiles.value_or(0) * 30) - owned("UNIT_BUILDER", ordered()) * 70;
    } else if (n == "UNIT_TRADER") {
        score = s.player.trade_routes_available.value_or(0) > 0 ? 185 : -80;
    } else if (soldier) {
        const double soldiers = s.Units([](const Unit& unit) { return ARMY.count(unit.type) != 0; }, ordered());
        const double desired = std::max(2.0, std::ceil(s.Cities() / 2));
        score = 60 + s.Threat() * 270 + std::max(0.0, desired - soldiers) * 55;
        if (OneOf(n, {"UNIT_ARCHER", "UNIT_CROSSBOWMAN"})) score += 35;
        if (n == "UNIT_WARRIOR" && soldiers >= desired) score -= 150;
    } else if (OneOf(n, {"BUILDING_WALLS", "BUILDING_CASTLE"})) {
        score = city.border || city.under_siege ? 80 + s.Threat() * 250 : -30;
    } else if (n == "BUILDING_GRANARY") {
        score = city.housing && city.population && *city.housing - *city.population <= 1 ? 175 : 75;
    } else if (n == "BUILDING_MONUMENT") {
        score = 110;
    } else if (n == "BUILDING_WATER_MILL") {
        score = 85;
    } else if (OneOf(n, {"DISTRICT_COMMERCIAL_HUB", "DISTRICT_HARBOR"})) {
        score = s.player.gold_per_turn.value_or(1) < 0 ? 250 : 100;
    } else if (OneOf(n, {"BUILDING_MARKET", "BUILDING_LIGHTHOUSE", "BUILDING_BANK"})) {
        score = s.player.gold_per_turn.value_or(1) < 0 ? 260 : 125;
    } else if (OneOf(n, {"DISTRICT_AQUEDUCT", "BUILDING_SEWER"})) {
        score = city.housing && city.population && *city.housing <= *city.population ? 210 : 20;
    } else if (OneOf(n, {"DISTRICT_ENTERTAINMENT_COMPLEX", "BUILDING_ARENA"})) {
        score = city.amenities.value_or(0) < -1 ? 230 : 10;
    } else if (n == "PROJECT_RESEARCH_GRANTS") {
        score = 55;
    } else if (n == "REPAIR") {
        score = 300;
    } else if (n == "PROJECT_CARBON_RECAPTURE") {
        score = 5;
    }

    if (city.buildings.count(n) && StartsWith(n, "BUILDING_")) score = -1000;
    if (s.Threat() > 0.7 && soldier) score += 100;
    if (city.under_siege && (space || n == "UNIT_SETTLER")) score -= 900;
    if (!space) score -= std::min(60.0, option.production_turns.value_or(0) * 1.5);
    return score;
}

double UnitAction(const Option& option, Situation& s, const Science::Memory& memory) {
    const std::string n = PlainName(option);
    const Unit& unit = s.UnitById(option.actor);
    std::string type = unit.type;
    if (type.empty())
        if (const auto* known = Look(memory.unit_types, option.actor)) type = *known;
    const double hp = unit.health ? *unit.health / unit.max_health.value_or(100) : 1;
    const bool civilian = OneOf(unit.role, {"settler", "builder", "trader"}) ||
                          OneOf(type, {"UNIT_SETTLER", "UNIT_BUILDER", "UNIT_TRADER"});
    const double threat = option.threat.value_or(0);

    double score = -50;
    if (n == "FOUND_CITY") {
        score = s.Cities() == 0 ? 1000 : 600;
        score = score + (option.fresh_water ? 40 : 0) + option.food_yield.value_or(0) * 8 + option.production_yield.value_or(0) * 8;
        score -= threat * 500;
        if (option.loyalty_per_turn && *option.loyalty_per_turn < -10) score -= 800;
    } else if (OneOf(n, {"RANGED_ATTACK", "ATTACK", "BOMBARD"})) {
        score = 100 + option.damage_dealt.value_or(0) * 3 - option.damage_taken.value_or(0) * 4;
        if (option.captures_city) score += 180;
        if (option.defends_city) score += 120;
        if (option.target_health && option.damage_dealt && *option.damage_dealt >= *option.target_health) score += 100;
        if (civilian) score = -1000;
        if (hp < 0.35 && !option.captures_city) score -= 200;
    } else if (n == "HEAL") {
        score = (1 - hp) * 420 - 20 - threat * 100;
    } else if (n == "FORTIFY") {
        score = hp < 0.7 ? 160 : 5;
        if (unit.role == "garrison" || option.defends_city) score += 75;
    } else if (n == "MOVE") {
        score = 20;
        const std::string place = Place(option.x, option.y);
        if (const auto* visits = Look(memory.visits, option.actor)) {
            const auto found = visits->find(place);
            if (found != visits->end()) score -= found->second * 35;
        }
        const auto* last = Look(memory.last, option.actor);
        if (last && *last == place) score -= 55;
        score = score + option.unrevealed_neighbors.value_or(0) * 16 + (option.goody_hut ? 110 : 0);
        if (option.destination_distance && option.origin_distance)
            score += (*option.origin_distance - *option.destination_distance) * 35;
        score -= threat * (civilian ? 450 : hp < 0.5 ? 250 : 70);
        if (option.escorts_settler) score += 70;
        if (option.defends_city) score += 100;
        if (option.retreats && hp < 0.5) score += 220;
    } else if (OneOf(n, {"BUILD_IMPROVEMENT", "REPAIR_IMPROVEMENT", "REPAIR", "REPAIR_ROUTE", "REMOVE_FEATURE"})) {
        score = 100 + option.food_gain.value_or(0) * 30 + option.production_gain.value_or(0) * 40 + option.science_gain.value_or(0) * 35;
        if (option.connects_resource) score += 85;
        if (option.powers_spaceport) score += 160;
        if (threat > 0.5) score -= 400;
        if (n == "REMOVE_FEATURE" && !option.production_gain) score -= 150;
    } else if (n == "UPGRADE") {
        score = s.Threat() > 0.5 ? 200 : 40;
        if (s.player.treasury.value_or(0) - option.gold_cost.value_or(0) < 100) score -= 150;
    } else if (n == "PROMOTE") {
        score = 150 + (option.heals_unit ? (1 - hp) * 200 : 0);
    } else if (OneOf(n, {"SLEEP", "SKIP"})) {
        score = -10;
    } else if (OneOf(n, {"FORM_CORPS", "FORM_ARMY"})) {
        score = 80 + s.Threat() * 50;
    } else if (n == "ESTABLISH_TRADE_ROUTE") {
        score = 100 + option.food.value_or(0) * 18 + option.production.value_or(0) * 25 + option.gold.value_or(0) * 8 +
                option.science.value_or(0) * 20;
        score -= threat * 200;
    } else if (n == "COUNTERSPY") {
        score = option.protects_spaceport ? 250 : 60;
    } else if (n == "SPY_OPERATION") {
        score = option.steals_technology ? 120 : 30;
    } else if (n == "ACTIVATE_GREAT_PERSON") {
        score = 200 + option.science.value_or(0) * 2 + option.space_production.value_or(0) * 3;
    } else if (OneOf(n, {"BUILDING_PRODUCTION", "DISTRICT_PRODUCTION", "PROJECT_PRODUCTION"})) {
        score = 210;
    } else if (n == "SPREAD_RELIGION") {
        score = 10;
    } else if (n == "REBASE") {
        score = 40 + (option.defends_city ? 80 : 0);
    } else if (n == "DELETE_UNIT") {
        score = -900;
    }
    return score;
}

double Diplomacy(const Option& option, Situation& s) {
    const std::string n = PlainName(option);
    const double reserve = s.Phase() == "space" ? 600 : 150, cost = option.gold_cost.value_or(0);
    double score = -80;
    if (OneOf(n, {"DECLARE_FRIENDSHIP", "ACCEPT_FRIENDSHIP", "RESEARCH_ALLIANCE"})) {
        score = 150;
    } else if (OneOf(n, {"MAKE_PEACE", "ACCEPT_PEACE"})) {
        score = 100 + s.Threat() * 150;
    } else if (n == "DECLARE_WAR") {
        score = -500;
    } else if (n == "OPEN_BORDERS") {
        score = option.reciprocal ? 60 : 5;
    } else if (OneOf(n, {"TRADE", "ACCEPT_DEAL"})) {
        score = option.gold_received.value_or(0) - cost + option.gold_per_turn_received.value_or(0) * 15;
        score = score + (option.new_luxury ? 100 : 0) + (option.needed_resource ? 80 : 0);
        score -= option.strategic_resource_given ? 180 : 0;
    } else if (n == "DENOUNCE") {
        score = -100;
    } else if (OneOf(n, {"DECLINE", "PASS"})) {
        score = 0;
    }
    if (cost > 0 && s.player.treasury.value_or(0) - cost < reserve) score -= 400;
    return score;
}

double GovernorPost(const Option& option, Situation& s, const Science::Memory& memory) {
    const std::string n = PlainName(option);
    if (n == "ASSIGN_GOVERNOR") {
        const City& city = s.CityAt(option.value, option.x, option.y);
        const auto* governor = Look(memory.governors, option.actor);
        double score = city.population.value_or(0) * 6 + city.production.value_or(0) * 2;
        if (governor && *governor == "GOVERNOR_THE_EDUCATOR") score += city.science.value_or(0) * 8;
        if (!memory.capital.empty() && Place(option.x, option.y) == memory.capital) score += 50;
        return score;
    }
    double score = Score(GOVERNORS, n);
    if (n == "GOVERNOR_PROMOTION_EDUCATOR_SPACE_INITIATIVE" && (s.Phase() == "space" || s.Phase() == "accelerate")) score = 400;
    score += option.space_production.value_or(0) * 20;
    score += option.science.value_or(0) * 15;
    if (option.defends_city) score += s.Threat() * 200;
    score += option.loyalty_gain.value_or(0) * 10;
    return score;
}

double GovernorMove(const Option& option, Situation& s, int owner) {
    if (PlainName(option) == "PASS") return 0;
    if (option.city_owner && *option.city_owner != owner) return -20;
    const auto value = [&](const City& city) {
        return city.population.value_or(0) * 6 + city.production.value_or(0) * 2 +
               (option.governor_name == "GOVERNOR_THE_EDUCATOR" ? city.science.value_or(0) * 8 : 0);
    };
    return value(s.CityById(option.city_id ? option.city_id : option.value)) - value(s.CityById(option.source_city_id)) - 10;
}

double Congress(const Option& option, Situation& s, int owner) {
    const std::string n = PlainName(option);
    if (n == "VOTES") return -option.value.value_or(1);
    // The space race comes first. Spend no favor on diplomatic victory points.
    if (option.resolution_name == "WC_RES_DIPLOVICTORY" && option.target_hash == owner) {
        if (option.value == 2) return 100;
        if (option.value == 1) return -1000;
    }
    double score = option.science_bonus.value_or(0) * 20 + option.production_bonus.value_or(0) * 20;
    if (option.blocks_own_victory) score -= 500;
    if (option.favor_cost && *option.favor_cost > s.player.favor.value_or(0) / 3) score -= 150;
    if (n == "ABSTAIN") score -= 5;
    return score;
}

double ScoreOption(const Decision& decision, const Option& option, Situation& s, const Science::Memory& memory) {
    const std::string n = PlainName(option);
    const std::string& kind = decision.kind;
    const Player& player = s.player;
    const double treasury = player.treasury.value_or(0);

    if (kind == "unit_selection") {
        if (n == "UNIT_SETTLER") return 200;
        if (n == "UNIT_SCOUT") return 150;
        return n == "UNIT_BUILDER" ? 100 : 10;
    }
    if (kind == "production" || kind == "production_control")
        return n == "KEEP_PRODUCTION" ? 10000 : Production(option, s, memory);
    if (kind == "unit") return UnitAction(option, s, memory);
    if (kind == "research" || kind == "civic") {
        double score = Score(kind == "research" ? RESEARCH : CIVICS, n);
        if (s.Threat() > 0.6 && OneOf(n, {"TECH_ARCHERY", "TECH_MACHINERY", "TECH_STEEL"})) score += 300;
        if (s.Phase() == "space" || s.Phase() == "accelerate") {
            if (OneOf(n, {"TECH_SMART_MATERIALS", "TECH_OFFWORLD_MISSION"})) score = 700;
            else if (OneOf(n, {"TECH_ROCKETRY", "TECH_SATELLITES", "TECH_NANOTECHNOLOGY"})) score = 650;
            else if (OneOf(n, {"CIVIC_SPACE_RACE", "CIVIC_GLOBALIZATION"})) score = 600;
        }
        if (option.boosted) score += 18;
        return score - std::min(30.0, option.turns_to_complete.value_or(0));
    }
    if (kind == "commemoration") {
        const bool expand = s.Phase() == "expand";
        return Score(COMMEMORATIONS, n) + (expand && n == "COMMEMORATION_INFRASTRUCTURE" ? 100 : 0);
    }
    if (kind == "diplomacy" || kind == "trade") return Diplomacy(option, s);
    if (StartsWith(kind, "diplomacy_")) {
        if (n == "POSITIVE") return 30;
        return OneOf(n, {"REJECT", "PASS", "ACKNOWLEDGE"}) ? 10 : 0;
    }
    if (kind == "spy_escape") return n == "DISTRICT_CITY_CENTER" ? 10 : 0;
    if (kind == "rebel_unit") return ARMY.count(n) ? 10 : 0;
    if (kind == "player_action") {
        if (n == "RECRUIT_GREAT_PERSON") return 180;
        if (n == "GIVE_INFLUENCE_TOKEN") return 40;
        if (n == "DIPLOMACY_MAKE_PEACE") return 100;
        if (n == "LEVY_MILITARY") return s.Threat() > 0.8 ? 60 : -100;
        return n == "PASS" ? 0 : -50;
    }
    if (kind == "city_economy") {
        if (n == "PASS") return 0;
        if (n != "OPEN_PURCHASES") return -10;
        // Once a turn for each city.
        const auto* seen = Look(memory.city_menu_turns, option.actor);
        if (seen && *seen == s.world.turn.value_or(0)) return -10;
        return treasury > 1000 || player.faith.value_or(0) > 500 ? 10 : -10;
    }
    if (kind == "city_purchases") {
        if (OneOf(n, {"PASS", "BACK"})) return 0;
        if (!StartsWith(n, "BUILDING_") && !StartsWith(n, "DISTRICT_") && !StartsWith(n, "UNIT_")) return -10;
        const bool gold = option.currency == "gold";
        const double balance = gold ? treasury : player.faith.value_or(0);
        return balance > (gold ? 1000 : 500) ? Production(option, s, memory) - 160 : -100;
    }
    if (kind == "city_yield_focus") return n == "BACK" ? 10 : 0;
    if (kind == "city_combat") return n == "PASS" ? 0 : 100 + option.damage_dealt.value_or(0);
    if (kind == "governor_optional") return GovernorMove(option, s, decision.owner);
    if (kind == "great_work") return OneOf(n, {"KEEP", "PASS", "KEEP_GREAT_WORKS"}) ? 10 : 0;
    if (kind == "government_optional") {
        if (OneOf(n, {"REASSIGN_POLICIES", "APPLY_POLICY_CHANGES"})) return 10;
        if (n == "PASS") return 0;
        if (n != "CHANGE_GOVERNMENT" || option.government_name.empty()) return -10;
        return Score(GOVERNMENTS, option.government_name) - Score(GOVERNMENTS, option.current_government_name) -
               option.anarchy_turns.value_or(0) * 40;
    }
    if (kind == "government") return Score(GOVERNMENTS, n) - option.anarchy_turns.value_or(0) * 40;
    if (kind == "policy" || kind == "policy_optional") {
        double score = Score(POLICY_CARDS, n);
        if (n == "POLICY_COLONIZATION" && s.Phase() != "expand") score = -50;
        if (n == "POLICY_DISCIPLINE" && s.Threat() > 0.5) score += 100;
        return score;
    }
    if (kind == "governor") return GovernorPost(option, s, memory);
    if (kind == "great_person") {
        if (OneOf(n, {"PASS", "DECLINE"})) return 0;
        double score = option.science.value_or(0) + option.space_production.value_or(0) * 3;
        if (option.person_class == "scientist") score += 180;
        if (option.person_class == "engineer") score += 130;
        if (option.gold_cost && treasury - *option.gold_cost < 200) score -= 500;
        return score;
    }
    if (kind == "congress") return Congress(option, s, decision.owner);
    if (kind == "city_citizens")
        return option.food_surplus.value_or(0) * 6 + option.production.value_or(0) * (s.Phase() == "space" ? 15 : 9) +
               option.science.value_or(0) * 10 - (option.starvation ? 1000 : 0);
    if (kind == "purchase") {
        const double score = Production(option, s, memory) - 100;
        const bool broke = treasury - option.gold_cost.value_or(0) < (s.Phase() == "space" ? 600 : 150);
        if (OneOf(n, {"PASS", "DECLINE"})) return 0;
        return broke ? score - 1000 : score;
    }
    if (kind == "religion") return Score(BELIEFS, n) - option.faith_cost.value_or(0) * 0.1;
    throw std::invalid_argument("the science policy cannot decide: " + kind);
}

} // namespace

Answer Science::Choose(const Decision& decision) {
    if (decision.options.empty()) throw std::invalid_argument("no legal options");
    if (decision.kind == "unit_selection")
        for (const Option& option : decision.options) m_memory.unit_types[*option.actor] = PlainName(option);

    Situation s(decision, m_memory);
    std::size_t best = decision.random;
    double best_score = ScoreOption(decision, decision.options[best], s, m_memory);
    for (std::size_t i = 0; i < decision.options.size(); ++i) {
        const double score = ScoreOption(decision, decision.options[i], s, m_memory);
        if (score > best_score) best = i, best_score = score;
    }
    const Option& chosen = decision.options[best];
    Remember(decision, chosen);

    char number[64];
    std::snprintf(number, sizeof number, " score=%.1f", best_score);
    std::string reason = "science" + (s.phase ? "/" + *s.phase : "") + " " + decision.kind + " " + PlainName(chosen) + number;
    if (s.threat) {
        std::snprintf(number, sizeof number, " threat=%.2f", *s.threat);
        reason += number;
    }
    return {best, reason};
}

void Science::Remember(const Decision& decision, const Option& chosen) {
    const std::string n = PlainName(chosen);
    if (decision.kind == "city_purchases") m_memory.city_menu_turns[*chosen.actor] = decision.observation.turn.value_or(0);
    if (decision.kind == "unit") {
        if (n == "FOUND_CITY") {
            if (m_memory.founded == 0 && chosen.origin_x && chosen.origin_y)
                m_memory.capital = Place(chosen.origin_x, chosen.origin_y);
            ++m_memory.founded;
        }
        if (n == "MOVE" && chosen.x && chosen.y) {
            const double actor = chosen.actor.value_or(0);
            const std::string place = Place(chosen.x, chosen.y);
            auto& visits = m_memory.visits[actor];
            auto& trail = m_memory.trails[actor];
            ++visits[place];
            if (trail.places.size() < TRAIL_LENGTH) {
                trail.places.push_back(place);
            } else {
                std::string& oldest = trail.places[trail.next];
                if (--visits[oldest] == 0) visits.erase(oldest);
                oldest = place;
                trail.next = (trail.next + 1) % TRAIL_LENGTH;
            }
            if (chosen.origin_x && chosen.origin_y) m_memory.last[actor] = Place(chosen.origin_x, chosen.origin_y);
        }
    } else if (decision.kind == "production") {
        ++m_memory.orders[CityKey(chosen)][n];
        if (n == "UNIT_SETTLER") ++m_memory.settlers_ordered;
    } else if (decision.kind == "governor" && StartsWith(n, "GOVERNOR_THE_")) {
        m_memory.governors[chosen.actor.value_or(0)] = n;
    }
}

} // namespace Policies

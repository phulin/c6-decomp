#pragma once

#include <cstdint>
#include <filesystem>
#include <string>

struct sqlite3;
struct sqlite3_stmt;

namespace c6::rules {

// Local adapter for immutable gameplay.sqlite exports. Only use constant,
// application-owned queries. Keep the catalog alive until its queries finish.
class Catalog {
public:
    explicit Catalog(const std::filesystem::path& file);
    ~Catalog();
    Catalog(const Catalog&) = delete;
    Catalog& operator=(const Catalog&) = delete;
private:
    friend class Query;
    sqlite3* db_ = nullptr;
};

class Query {
public:
    Query(const Catalog&, const char* sql);
    ~Query();
    Query(const Query&) = delete;
    Query& operator=(const Query&) = delete;
    bool Next();
    [[nodiscard]] std::int32_t Integer(int column) const;
    [[nodiscard]] bool Boolean(int column) const;
    [[nodiscard]] std::string Text(int column) const;
private:
    sqlite3* db_;
    sqlite3_stmt* statement_ = nullptr;
    bool done_ = false;
};

} // namespace c6::rules

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::GlobalParameters
namespace GameCore::Game {
class GlobalParameters {
public:
    // XP2 declaration 0x29ad530
    GlobalParameters(Database::IDatabaseConnection1 * pDB);
    // XP2 declaration 0x29ad540  stock global
    void Initialize(Database::IDatabaseConnection1 * pDB);
private:
    int m_AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS;  // offset 0x0
public:
    // XP2 declaration 0x2b34c90  stock global
    int AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS() const;
private:
    int m_AGENDAS_MAJOR_CIV_RANDOM_AGENDAS;  // offset 0x4
public:
    // XP2 declaration 0x2b34c80  stock global
    int AGENDAS_MAJOR_CIV_RANDOM_AGENDAS() const;
private:
    float m_AI_BASE_LUXURY_VALUE;  // offset 0x8
public:
    // No separate body
    float AI_BASE_LUXURY_VALUE() const;
private:
    int m_AI_CURRENT_TASK_BIAS;  // offset 0xc
public:
    // XP2 declaration 0x1fe4cc0
    int AI_CURRENT_TASK_BIAS() const;
private:
    float m_AI_DISCOUNT_RATE;  // offset 0x10
public:
    // XP2 declaration 0x2101ba0
    float AI_DISCOUNT_RATE() const;
private:
    int m_AI_ISLAND_COAST_PERCENTAGE;  // offset 0x14
public:
    // XP2 declaration 0x2127c50
    int AI_ISLAND_COAST_PERCENTAGE() const;
private:
    int m_AI_TRADE_VALUE_FOR_AID;  // offset 0x18
public:
    // XP2 declaration 0x206de20
    int AI_TRADE_VALUE_FOR_AID() const;
private:
    int m_AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS;  // offset 0x1c
public:
    // XP2 declaration 0x208e8e0
    int AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() const;
private:
    int m_AI_TURNS_BETWEEN_PEACE_OFFERS;  // offset 0x20
public:
    // XP2 declaration 0x208ea50
    int AI_TURNS_BETWEEN_PEACE_OFFERS() const;
private:
    int m_AI_TURNS_BETWEEN_TRADES;  // offset 0x24
public:
    // XP2 declaration 0x208ebf0
    int AI_TURNS_BETWEEN_TRADES() const;
private:
    float m_AI_ZONE_OF_CONTROL_DISCOUNT;  // offset 0x28
public:
    // XP2 declaration 0x20df1a0
    float AI_ZONE_OF_CONTROL_DISCOUNT() const;
private:
    int m_ALLIANCE_LEVEL_COUNT;  // offset 0x2c
public:
    // XP2 declaration 0x2747490
    int ALLIANCE_LEVEL_COUNT() const;
private:
    int m_ALLIANCE_LEVEL_THREE_XP;  // offset 0x30
public:
    // XP2 declaration 0x27cf1c0  stock global
    int ALLIANCE_LEVEL_THREE_XP() const;
private:
    int m_ALLIANCE_LEVEL_TWO_XP;  // offset 0x34
public:
    // XP2 declaration 0x27cf1b0  stock global
    int ALLIANCE_LEVEL_TWO_XP() const;
private:
    int m_ALLIANCE_POINTS_FOR_DEAL;  // offset 0x38
public:
    // No separate body
    int ALLIANCE_POINTS_FOR_DEAL() const;
private:
    int m_ALLIANCE_POINTS_FOR_SOCIETY;  // offset 0x3c
public:
    // XP2 declaration 0x29887b0  stock global
    int ALLIANCE_POINTS_FOR_SOCIETY() const;
private:
    int m_ALLIANCE_POINTS_FOR_TRADE;  // offset 0x40
public:
    // XP2 declaration 0x2988780  stock global
    int ALLIANCE_POINTS_FOR_TRADE() const;
private:
    int m_ALLIANCE_POINTS_MULTIPLIER;  // offset 0x44
public:
    // XP2 declaration 0x2988770  stock global
    int ALLIANCE_POINTS_MULTIPLIER() const;
private:
    int m_ARCHAEOLOGY_MAX_ERA;  // offset 0x48
public:
    // XP2 declaration 0x29613f0  stock global
    int ARCHAEOLOGY_MAX_ERA() const;
private:
    int m_ARCHAEOLOGY_SITES_PER_CIV_LAND;  // offset 0x4c
public:
    // XP2 declaration 0x2961020  stock global
    int ARCHAEOLOGY_SITES_PER_CIV_LAND() const;
private:
    int m_ARCHAEOLOGY_SITES_PER_CIV_SEA;  // offset 0x50
public:
    // XP2 declaration 0x2961030  stock global
    int ARCHAEOLOGY_SITES_PER_CIV_SEA() const;
private:
    float m_AVOID_FEATURE_MAX_MULTIPLIER;  // offset 0x54
public:
    // XP2 declaration 0x2d19cd0  stock global
    float AVOID_FEATURE_MAX_MULTIPLIER() const;
private:
    int m_AVOID_FEATURE_MAX_THRESHOLD;  // offset 0x58
public:
    // XP2 declaration 0x2d19ce0  stock global
    int AVOID_FEATURE_MAX_THRESHOLD() const;
private:
    int m_BARBARIAN_BOLDNESS_PER_CAMP_ATTACK;  // offset 0x5c
public:
    // No separate body
    int BARBARIAN_BOLDNESS_PER_CAMP_ATTACK() const;
private:
    int m_BARBARIAN_BOLDNESS_PER_KILL;  // offset 0x60
public:
    // XP2 declaration 0x28297a0  stock global
    int BARBARIAN_BOLDNESS_PER_KILL() const;
private:
    int m_BARBARIAN_BOLDNESS_PER_SCOUT_LOST;  // offset 0x64
public:
    // XP2 declaration 0x28297b0  stock global
    int BARBARIAN_BOLDNESS_PER_SCOUT_LOST() const;
private:
    int m_BARBARIAN_BOLDNESS_PER_TURN;  // offset 0x68
public:
    // XP2 declaration 0x2829570  stock global
    int BARBARIAN_BOLDNESS_PER_TURN() const;
private:
    int m_BARBARIAN_BOLDNESS_PER_UNIT_LOST;  // offset 0x6c
public:
    // XP2 declaration 0x28297c0  stock global
    int BARBARIAN_BOLDNESS_PER_UNIT_LOST() const;
private:
    int m_BARBARIAN_CAMP_COASTAL_SPAWN_ROLL;  // offset 0x70
public:
    // No separate body
    int BARBARIAN_CAMP_COASTAL_SPAWN_ROLL() const;
private:
    int m_BARBARIAN_CAMP_EXTRA_DISTANCE_PER_LOW_DIFFICULTY;  // offset 0x74
public:
    // XP2 declaration 0x2832f60  stock global
    int BARBARIAN_CAMP_EXTRA_DISTANCE_PER_LOW_DIFFICULTY() const;
private:
    int m_BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD;  // offset 0x78
public:
    // XP2 declaration 0x2832d90  stock global
    int BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD() const;
private:
    int m_BARBARIAN_CAMP_MAX_PER_MAJOR_CIV;  // offset 0x7c
public:
    // XP2 declaration 0x28325b0  stock global
    int BARBARIAN_CAMP_MAX_PER_MAJOR_CIV() const;
private:
    int m_BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP;  // offset 0x80
public:
    // XP2 declaration 0x2832f30  stock global
    int BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP() const;
private:
    int m_BARBARIAN_CAMP_MINIMUM_DISTANCE_CITY;  // offset 0x84
public:
    // XP2 declaration 0x2832f50  stock global
    int BARBARIAN_CAMP_MINIMUM_DISTANCE_CITY() const;
private:
    int m_BARBARIAN_CAMP_ODDS_OF_NEW_CAMP_SPAWNING;  // offset 0x88
public:
    // No separate body
    int BARBARIAN_CAMP_ODDS_OF_NEW_CAMP_SPAWNING() const;
private:
    int m_BARBARIAN_CLANS_BRIBE_COST_PER_CITY;  // offset 0x8c
public:
    // XP2 declaration 0x263db50
    int BARBARIAN_CLANS_BRIBE_COST_PER_CITY() const;
private:
    int m_BARBARIAN_CLANS_CIV_CONVERSION_INCREMENT_CHANCE;  // offset 0x90
public:
    // XP2 declaration 0x2829490
    int BARBARIAN_CLANS_CIV_CONVERSION_INCREMENT_CHANCE() const;
private:
    int m_BARBARIAN_CLANS_CIV_CONVERSION_POINTS_STANDARD;  // offset 0x94
public:
    // XP2 declaration 0x263cda0
    int BARBARIAN_CLANS_CIV_CONVERSION_POINTS_STANDARD() const;
private:
    float m_BARBARIAN_CLANS_HIRE_COST_SCALAR;  // offset 0x98
public:
    // XP2 declaration 0x263db40
    float BARBARIAN_CLANS_HIRE_COST_SCALAR() const;
private:
    float m_BARBARIAN_CLANS_RANSOM_COST_SCALAR;  // offset 0x9c
public:
    // XP2 declaration 0x263db60
    float BARBARIAN_CLANS_RANSOM_COST_SCALAR() const;
private:
    int m_BARBARIAN_CLANS_TECH_STEAL_INTERVAL_STANDARD;  // offset 0xa0
public:
    // XP2 declaration 0x28294a0
    int BARBARIAN_CLANS_TECH_STEAL_INTERVAL_STANDARD() const;
private:
    int m_BARBARIAN_CLANS_TECH_STEAL_VARIANCE_STANDARD;  // offset 0xa4
public:
    // XP2 declaration 0x28294b0
    int BARBARIAN_CLANS_TECH_STEAL_VARIANCE_STANDARD() const;
private:
    int m_BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD;  // offset 0xa8
public:
    // XP2 declaration 0x263cf20
    int BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD() const;
private:
    int m_BARBARIAN_CLANS_UNIQUE_UNIT_STRENGTH_RANGE;  // offset 0xac
public:
    // XP2 declaration 0x263d4b0
    int BARBARIAN_CLANS_UNIQUE_UNIT_STRENGTH_RANGE() const;
private:
    int m_BARBARIAN_DEFENSE_ALL_UNITS;  // offset 0xb0
public:
    // XP2 declaration 0x21acb50
    int BARBARIAN_DEFENSE_ALL_UNITS() const;
private:
    int m_BARBARIAN_DEFENSE_RANGED_UNITS;  // offset 0xb4
public:
    // XP2 declaration 0x21acb60
    int BARBARIAN_DEFENSE_RANGED_UNITS() const;
private:
    int m_BARBARIAN_LOWER_THROTTLE_PER_DIFFICULTY;  // offset 0xb8
public:
    // XP2 declaration 0x2832cb0  stock global
    int BARBARIAN_LOWER_THROTTLE_PER_DIFFICULTY() const;
private:
    int m_BARBARIAN_MAX_THROTTLE_PER_RAID;  // offset 0xbc
public:
    // XP2 declaration 0x2832ca0  stock global
    int BARBARIAN_MAX_THROTTLE_PER_RAID() const;
private:
    int m_BARBARIAN_NUM_RANDOM_UNIT_CHOICES;  // offset 0xc0
public:
    // No separate body
    int BARBARIAN_NUM_RANDOM_UNIT_CHOICES() const;
private:
    int m_BARBARIAN_RELEASE_VARIATION;  // offset 0xc4
public:
    // No separate body
    int BARBARIAN_RELEASE_VARIATION() const;
private:
    int m_BARBARIAN_TECH_PERCENT;  // offset 0xc8
public:
    // XP2 declaration 0x2832d20  stock global
    int BARBARIAN_TECH_PERCENT() const;
private:
    int m_BONUS_RESOURCE_FERTILITY;  // offset 0xcc
public:
    // XP2 declaration 0x2d12e10  stock global
    int BONUS_RESOURCE_FERTILITY() const;
private:
    int m_CAPITAL_IDENTITY_PRESSURE_MAXIMUM;  // offset 0xd0
public:
    // XP2 declaration 0x28790e0  stock global
    int CAPITAL_IDENTITY_PRESSURE_MAXIMUM() const;
private:
    int m_CAPITAL_IDENTITY_PRESSURE_MINIMUM;  // offset 0xd4
public:
    // XP2 declaration 0x28790f0  stock global
    int CAPITAL_IDENTITY_PRESSURE_MINIMUM() const;
private:
    int m_CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MAXIUMUM_BASE;  // offset 0xd8
public:
    // XP2 declaration 0x2a6c650  stock global
    int CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MAXIUMUM_BASE() const;
private:
    int m_CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MINIMUM;  // offset 0xdc
public:
    // XP2 declaration 0x28790d0  stock global
    int CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MINIMUM() const;
private:
    int m_CITIZEN_IDENTITY_GREAT_WORK_RADIUS_CUTOFF;  // offset 0xe0
public:
    // XP2 declaration 0x2879970  stock global
    int CITIZEN_IDENTITY_GREAT_WORK_RADIUS_CUTOFF() const;
private:
    int m_CITIZEN_IDENTITY_PRESSURE_BASE;  // offset 0xe4
public:
    // XP2 declaration 0x287ece0  stock global
    int CITIZEN_IDENTITY_PRESSURE_BASE() const;
private:
    int m_CITIZEN_IDENTITY_PRESSURE_CAPITAL;  // offset 0xe8
public:
    // XP2 declaration 0x2878ff0  stock global
    int CITIZEN_IDENTITY_PRESSURE_CAPITAL() const;
private:
    int m_CITIZEN_IDENTITY_PRESSURE_MOD_CULTURAL_DOMINANCE;  // offset 0xec
public:
    // XP2 declaration 0x28791a0  stock global
    int CITIZEN_IDENTITY_PRESSURE_MOD_CULTURAL_DOMINANCE() const;
private:
    int m_CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF;  // offset 0xf0
public:
    // XP2 declaration 0x2878f70  stock global
    int CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF() const;
private:
    int m_CITIZEN_IDENTITY_WONDER_RADIUS_CUTOFF;  // offset 0xf4
public:
    // XP2 declaration 0x2879e60  stock global
    int CITIZEN_IDENTITY_WONDER_RADIUS_CUTOFF() const;
private:
    int m_CITY_AMENITIES_FOR_FREE;  // offset 0xf8
public:
    // XP2 declaration 0x2be5810  stock global
    int CITY_AMENITIES_FOR_FREE() const;
private:
    int m_CITY_CAPTURED_DAMAGE_PERCENTAGE;  // offset 0xfc
public:
    // XP2 declaration 0x28bcf10  stock global
    int CITY_CAPTURED_DAMAGE_PERCENTAGE() const;
private:
    bool m_CITY_CENTER_TRAIN_WHEN_CONTAMINATED;  // offset 0x100
public:
    // XP2 declaration 0x285fa60  stock global
    bool CITY_CENTER_TRAIN_WHEN_CONTAMINATED() const;
private:
    int m_CITY_FOOD_CONSUMPTION_PER_POPULATION;  // offset 0x104
public:
    // XP2 declaration 0x2be5850  stock global
    int CITY_FOOD_CONSUMPTION_PER_POPULATION() const;
private:
    float m_CITY_GROWTH_EXPONENT;  // offset 0x108
public:
    // XP2 declaration 0x2be5840  stock global
    float CITY_GROWTH_EXPONENT() const;
private:
    int m_CITY_GROWTH_MULTIPLIER;  // offset 0x10c
public:
    // XP2 declaration 0x2be5830  stock global
    int CITY_GROWTH_MULTIPLIER() const;
private:
    float m_CITY_GROWTH_OCCUPATION_MULTIPLIER;  // offset 0x110
public:
    // XP2 declaration 0x288c5c0
    float CITY_GROWTH_OCCUPATION_MULTIPLIER() const;
private:
    int m_CITY_GROWTH_THRESHOLD;  // offset 0x114
public:
    // XP2 declaration 0x2be5820  stock global
    int CITY_GROWTH_THRESHOLD() const;
private:
    int m_CITY_HOUSING_LEFT_25PCT_GROWTH;  // offset 0x118
public:
    // XP2 declaration 0x2be5870  stock global
    int CITY_HOUSING_LEFT_25PCT_GROWTH() const;
private:
    int m_CITY_HOUSING_LEFT_50PCT_GROWTH;  // offset 0x11c
public:
    // XP2 declaration 0x2be5880  stock global
    int CITY_HOUSING_LEFT_50PCT_GROWTH() const;
private:
    int m_CITY_HOUSING_LEFT_ZERO_GROWTH;  // offset 0x120
public:
    // XP2 declaration 0x2be5860  stock global
    int CITY_HOUSING_LEFT_ZERO_GROWTH() const;
private:
    int m_CITY_MAX_BUY_PLOT_RANGE;  // offset 0x124
public:
    // XP2 declaration 0x2889790  stock global
    int CITY_MAX_BUY_PLOT_RANGE() const;
private:
    int m_CITY_MIN_DISTANCE_FOR_INCURSION;  // offset 0x128
public:
    // XP2 declaration 0x206dfb0  stock global
    int CITY_MIN_DISTANCE_FOR_INCURSION() const;
private:
    int m_CITY_MIN_RANGE;  // offset 0x12c
public:
    // XP2 declaration 0x212a130  stock global
    int CITY_MIN_RANGE() const;
private:
    int m_CITY_MOVEMENT_COST;  // offset 0x130
public:
    // XP2 declaration 0x2bcad50  stock global
    int CITY_MOVEMENT_COST() const;
private:
    int m_CITY_NORMAL_PLOT_WORKER_CAPACITY;  // offset 0x134
public:
    // XP2 declaration 0x2871090  stock global
    int CITY_NORMAL_PLOT_WORKER_CAPACITY() const;
private:
    int m_CITY_POP_PER_AMENITY;  // offset 0x138
public:
    // XP2 declaration 0x2be5800  stock global
    int CITY_POP_PER_AMENITY() const;
private:
    int m_CITY_POPULATION_AQUEDUCT_BOOST;  // offset 0x13c
public:
    // XP2 declaration 0x21d5980  stock global
    int CITY_POPULATION_AQUEDUCT_BOOST() const;
private:
    int m_CITY_POPULATION_AQUEDUCT_MIN;  // offset 0x140
public:
    // XP2 declaration 0x288c6b0  stock global
    int CITY_POPULATION_AQUEDUCT_MIN() const;
private:
    int m_CITY_POPULATION_COAST;  // offset 0x144
public:
    // XP2 declaration 0x288c6a0  stock global
    int CITY_POPULATION_COAST() const;
private:
    float m_CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE;  // offset 0x148
public:
    // XP2 declaration 0x2a5cd20  stock global
    float CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE() const;
private:
    int m_CITY_POPULATION_NO_WATER;  // offset 0x14c
public:
    // XP2 declaration 0x288c660  stock global
    int CITY_POPULATION_NO_WATER() const;
private:
    int m_CITY_POPULATION_RIVER_LAKE;  // offset 0x150
public:
    // XP2 declaration 0x288c690  stock global
    int CITY_POPULATION_RIVER_LAKE() const;
private:
    int m_CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA;  // offset 0x154
public:
    // XP2 declaration 0x297a960  stock global
    int CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA() const;
private:
    int m_CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA;  // offset 0x158
public:
    // XP2 declaration 0x297a970  stock global
    int CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA() const;
private:
    int m_CLIMATE_CHANGE_PERCENT_COASTAL_LOWLANDS;  // offset 0x15c
public:
    // No separate body
    int CLIMATE_CHANGE_PERCENT_COASTAL_LOWLANDS() const;
private:
    int m_CLIMATE_CO2_PERCENT_FROM_UNITS;  // offset 0x160
public:
    // XP2 declaration 0x29744b0  stock global
    int CLIMATE_CO2_PERCENT_FROM_UNITS() const;
private:
    int m_COAST_FERTILITY;  // offset 0x164
public:
    // XP2 declaration 0x2d12e20  stock global
    int COAST_FERTILITY() const;
private:
    int m_COASTAL_RAID_ADVANCED_MOVEMENT_COST;  // offset 0x168
public:
    // XP2 declaration 0x2be2570  stock global
    int COASTAL_RAID_ADVANCED_MOVEMENT_COST() const;
private:
    int m_COMBAT_AIR_SUPPORT_BONUS_MODIFIER;  // offset 0x16c
public:
    // XP2 declaration 0x2be2380  stock global
    int COMBAT_AIR_SUPPORT_BONUS_MODIFIER() const;
private:
    int m_COMBAT_AMPHIBIOUS_ATTACK_PENALTY;  // offset 0x170
public:
    // XP2 declaration 0x2be23c0  stock global
    int COMBAT_AMPHIBIOUS_ATTACK_PENALTY() const;
private:
    int m_COMBAT_ANTI_AIR_SUPPORT_BONUS_MODIFIER;  // offset 0x174
public:
    // XP2 declaration 0x2be2390  stock global
    int COMBAT_ANTI_AIR_SUPPORT_BONUS_MODIFIER() const;
private:
    int m_COMBAT_ARMY_ANTIAIR_STRENGTH_MODIFIER;  // offset 0x178
public:
    // XP2 declaration 0x2c2c510  stock global
    int COMBAT_ARMY_ANTIAIR_STRENGTH_MODIFIER() const;
private:
    int m_COMBAT_ARMY_STRENGTH_MODIFIER;  // offset 0x17c
public:
    // XP2 declaration 0x2004510  stock global
    int COMBAT_ARMY_STRENGTH_MODIFIER() const;
private:
    int m_COMBAT_BASE_CAPTURE_STRENGTH_DIFFERENCE;  // offset 0x180
public:
    // XP2 declaration 0x2be24b0  stock global
    int COMBAT_BASE_CAPTURE_STRENGTH_DIFFERENCE() const;
private:
    int m_COMBAT_BASE_DAMAGE;  // offset 0x184
public:
    // XP2 declaration 0x2be2130  stock global
    int COMBAT_BASE_DAMAGE() const;
private:
    int m_COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER;  // offset 0x188
public:
    // XP2 declaration 0x213ce20  stock global
    int COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER() const;
private:
    bool m_COMBAT_CITIES_OCCUPIED_FOREVER;  // offset 0x18c
public:
    // XP2 declaration 0x281a3c0  stock global
    bool COMBAT_CITIES_OCCUPIED_FOREVER() const;
private:
    int m_COMBAT_CITY_RANGED_DAMAGE_THRESHOLD;  // offset 0x190
public:
    // No separate body
    int COMBAT_CITY_RANGED_DAMAGE_THRESHOLD() const;
private:
    int m_COMBAT_CORPS_ANTIAIR_STRENGTH_MODIFIER;  // offset 0x194
public:
    // XP2 declaration 0x2c2c500  stock global
    int COMBAT_CORPS_ANTIAIR_STRENGTH_MODIFIER() const;
private:
    int m_COMBAT_CORPS_STRENGTH_MODIFIER;  // offset 0x198
public:
    // XP2 declaration 0x2004500  stock global
    int COMBAT_CORPS_STRENGTH_MODIFIER() const;
private:
    float m_COMBAT_DAMAGE_MULTIPLIER_MINIMUM;  // offset 0x19c
public:
    // No separate body
    float COMBAT_DAMAGE_MULTIPLIER_MINIMUM() const;
private:
    int m_COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD;  // offset 0x1a0
public:
    // XP2 declaration 0x2be2190  stock global
    int COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD() const;
private:
    int m_COMBAT_DEFENSE_DAMAGE_PERCENT_MELEE;  // offset 0x1a4
public:
    // XP2 declaration 0x2be21a0  stock global
    int COMBAT_DEFENSE_DAMAGE_PERCENT_MELEE() const;
private:
    int m_COMBAT_DEFENSE_DAMAGE_PERCENT_RANGED;  // offset 0x1a8
public:
    // XP2 declaration 0x2be21b0  stock global
    int COMBAT_DEFENSE_DAMAGE_PERCENT_RANGED() const;
private:
    int m_COMBAT_DISTRICT_STRENGTH_REDUCTION;  // offset 0x1ac
public:
    // No separate body
    int COMBAT_DISTRICT_STRENGTH_REDUCTION() const;
private:
    int m_COMBAT_FLANKING_BONUS_MODIFIER;  // offset 0x1b0
public:
    // XP2 declaration 0x2be2340  stock global
    int COMBAT_FLANKING_BONUS_MODIFIER() const;
private:
    int m_COMBAT_GARRISON_MILITIA_MODIFIER;  // offset 0x1b4
public:
    // XP2 declaration 0x2921a60  stock global
    int COMBAT_GARRISON_MILITIA_MODIFIER() const;
private:
    int m_COMBAT_HEAL_CITY_GARRISON;  // offset 0x1b8
public:
    // XP2 declaration 0x2167850  stock global
    int COMBAT_HEAL_CITY_GARRISON() const;
private:
    int m_COMBAT_HEAL_CITY_OUTER_DEFENSES;  // offset 0x1bc
public:
    // XP2 declaration 0x285f850  stock global
    int COMBAT_HEAL_CITY_OUTER_DEFENSES() const;
private:
    int m_COMBAT_HEAL_LAND_ENEMY;  // offset 0x1c0
public:
    // XP2 declaration 0x2bf5690  stock global
    int COMBAT_HEAL_LAND_ENEMY() const;
private:
    int m_COMBAT_HEAL_LAND_FRIENDLY;  // offset 0x1c4
public:
    // XP2 declaration 0x2bf5680  stock global
    int COMBAT_HEAL_LAND_FRIENDLY() const;
private:
    int m_COMBAT_HEAL_LAND_NEUTRAL;  // offset 0x1c8
public:
    // XP2 declaration 0x2bf56a0  stock global
    int COMBAT_HEAL_LAND_NEUTRAL() const;
private:
    int m_COMBAT_HEAL_NAVAL_ENEMY;  // offset 0x1cc
public:
    // XP2 declaration 0x2bf55e0  stock global
    int COMBAT_HEAL_NAVAL_ENEMY() const;
private:
    int m_COMBAT_HEAL_NAVAL_FRIENDLY;  // offset 0x1d0
public:
    // XP2 declaration 0x2bf55c0  stock global
    int COMBAT_HEAL_NAVAL_FRIENDLY() const;
private:
    int m_COMBAT_HEAL_NAVAL_NEUTRAL;  // offset 0x1d4
public:
    // XP2 declaration 0x2bf5600  stock global
    int COMBAT_HEAL_NAVAL_NEUTRAL() const;
private:
    int m_COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN;  // offset 0x1d8
public:
    // XP2 declaration 0x285fc70  stock global
    int COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN() const;
private:
    int m_COMBAT_HEAL_RELIGIOUS_CHARGE;  // offset 0x1dc
public:
    // XP2 declaration 0x2da8aa0  stock global
    int COMBAT_HEAL_RELIGIOUS_CHARGE() const;
private:
    bool m_COMBAT_KEEP_ALL_CITIES_ON_CAPTURE;  // offset 0x1e0
public:
    // XP2 declaration 0x28e1170  stock global
    bool COMBAT_KEEP_ALL_CITIES_ON_CAPTURE() const;
private:
    int m_COMBAT_MAX_EXTRA_DAMAGE;  // offset 0x1e4
public:
    // XP2 declaration 0x2be20d0  stock global
    int COMBAT_MAX_EXTRA_DAMAGE() const;
private:
    int m_COMBAT_MAX_HIT_POINTS;  // offset 0x1e8
public:
    // XP2 declaration 0x21c1170  stock global
    int COMBAT_MAX_HIT_POINTS() const;
private:
    int m_COMBAT_MAX_NUM_ATTACKS;  // offset 0x1ec
public:
    // XP2 declaration 0x2c2c480  stock global
    int COMBAT_MAX_NUM_ATTACKS() const;
private:
    int m_COMBAT_MIN_CIVILIAN_DAMAGE_PERCENT;  // offset 0x1f0
public:
    // XP2 declaration 0x2be2150  stock global
    int COMBAT_MIN_CIVILIAN_DAMAGE_PERCENT() const;
private:
    int m_COMBAT_MIN_HEALTH_PERCENT_TO_ADVANCED_AIR_PILLAGE;  // offset 0x1f4
public:
    // XP2 declaration 0x2be2490  stock global
    int COMBAT_MIN_HEALTH_PERCENT_TO_ADVANCED_AIR_PILLAGE() const;
private:
    int m_COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE;  // offset 0x1f8
public:
    // XP2 declaration 0x2be24a0  stock global
    int COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE() const;
private:
    int m_COMBAT_MINIMUM_CITY_STRIKE_STRENGTH;  // offset 0x1fc
public:
    // XP2 declaration 0x2b85400  stock global
    int COMBAT_MINIMUM_CITY_STRIKE_STRENGTH() const;
private:
    int m_COMBAT_MINIMUM_DAMAGE;  // offset 0x200
public:
    // XP2 declaration 0x2be2120  stock global
    int COMBAT_MINIMUM_DAMAGE() const;
private:
    int m_COMBAT_MINIMUM_GARRISON_STRENGTH;  // offset 0x204
public:
    // No separate body
    int COMBAT_MINIMUM_GARRISON_STRENGTH() const;
private:
    int m_COMBAT_POPULATION_PER_STRENGTH;  // offset 0x208
public:
    // XP2 declaration 0x2be23b0
    int COMBAT_POPULATION_PER_STRENGTH() const;
private:
    int m_COMBAT_POWER_DAMPENER;  // offset 0x20c
public:
    // XP2 declaration 0x2be2140  stock global
    int COMBAT_POWER_DAMPENER() const;
private:
    float m_COMBAT_POWER_SCALING;  // offset 0x210
public:
    // XP2 declaration 0x20dec00  stock global
    float COMBAT_POWER_SCALING() const;
private:
    int m_COMBAT_PUSHBACK_STRENGTH_MODIFIER;  // offset 0x214
public:
    // XP2 declaration 0x28e1310  stock global
    int COMBAT_PUSHBACK_STRENGTH_MODIFIER() const;
private:
    int m_COMBAT_RANGED_VS_DISTRICT_STRENGTH_MODIFIER;  // offset 0x218
public:
    // XP2 declaration 0x2be2450  stock global
    int COMBAT_RANGED_VS_DISTRICT_STRENGTH_MODIFIER() const;
private:
    bool m_COMBAT_RAZE_ANY_CITY;  // offset 0x21c
public:
    // XP2 declaration 0x2bf1e90  stock global
    bool COMBAT_RAZE_ANY_CITY() const;
private:
    int m_COMBAT_RELIGIOUS_FOLLOWING_CITY_TILE;  // offset 0x220
public:
    // XP2 declaration 0x2be2300  stock global
    int COMBAT_RELIGIOUS_FOLLOWING_CITY_TILE() const;
private:
    int m_COMBAT_RELIGIOUS_HOLY_CITY_TILE;  // offset 0x224
public:
    // XP2 declaration 0x2be2310  stock global
    int COMBAT_RELIGIOUS_HOLY_CITY_TILE() const;
private:
    int m_COMBAT_RIVER_DEFENSE;  // offset 0x228
public:
    // XP2 declaration 0x2be22f0  stock global
    int COMBAT_RIVER_DEFENSE() const;
private:
    float m_COMBAT_STRENGTH_FROM_ENVOYS;  // offset 0x22c
public:
    // XP2 declaration 0x2921a90  stock global
    float COMBAT_STRENGTH_FROM_ENVOYS() const;
private:
    int m_COMBAT_STRENGTH_REDUCTION_INSUFFICIENT_FUEL;  // offset 0x230
public:
    // No separate body
    int COMBAT_STRENGTH_REDUCTION_INSUFFICIENT_FUEL() const;
private:
    int m_COMBAT_SUPPORT_BONUS_MODIFIER;  // offset 0x234
public:
    // XP2 declaration 0x2be2360  stock global
    int COMBAT_SUPPORT_BONUS_MODIFIER() const;
private:
    int m_COMBAT_WOUNDED_DAMAGE_MULTIPLIER;  // offset 0x238
public:
    // XP2 declaration 0x20044f0  stock global
    int COMBAT_WOUNDED_DAMAGE_MULTIPLIER() const;
private:
    int m_COMBAT_WOUNDED_DISTRICT_DAMAGE_MULTIPLIER;  // offset 0x23c
public:
    // XP2 declaration 0x2be2460  stock global
    int COMBAT_WOUNDED_DISTRICT_DAMAGE_MULTIPLIER() const;
private:
    int m_COMMEMORATE_BASE_CHOICES_ALLOWED;  // offset 0x240
public:
    // XP2 declaration 0x299ded0  stock global
    int COMMEMORATE_BASE_CHOICES_ALLOWED() const;
private:
    int m_COMMEMORATE_OPTIONS_MAX;  // offset 0x244
public:
    // XP2 declaration 0x299e3b0  stock global
    int COMMEMORATE_OPTIONS_MAX() const;
private:
    int m_CORPORATION_NUM_REQUIRED_RESOURCES;  // offset 0x248
public:
    // XP2 declaration 0x264caf0
    int CORPORATION_NUM_REQUIRED_RESOURCES() const;
private:
    int m_CULTURE_COST_FIRST_PLOT;  // offset 0x24c
public:
    // XP2 declaration 0x2883080  stock global
    int CULTURE_COST_FIRST_PLOT() const;
private:
    float m_CULTURE_COST_LATER_PLOT_EXPONENT;  // offset 0x250
public:
    // XP2 declaration 0x2883090  stock global
    float CULTURE_COST_LATER_PLOT_EXPONENT() const;
private:
    int m_CULTURE_COST_LATER_PLOT_MULTIPLIER;  // offset 0x254
public:
    // XP2 declaration 0x28830a0  stock global
    int CULTURE_COST_LATER_PLOT_MULTIPLIER() const;
private:
    int m_CULTURE_PERCENTAGE_YIELD_PER_POP;  // offset 0x258
public:
    // XP2 declaration 0x289c460  stock global
    int CULTURE_PERCENTAGE_YIELD_PER_POP() const;
private:
    int m_DARK_AGE_SCORE_BASE_THRESHOLD;  // offset 0x25c
public:
    // XP2 declaration 0x299d830  stock global
    int DARK_AGE_SCORE_BASE_THRESHOLD() const;
private:
    int m_DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED;  // offset 0x260
public:
    // XP2 declaration 0x242d280  stock global
    int DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED() const;
private:
    int m_DIPLOMACY_ADJACENT_EMPIRE_RANGE;  // offset 0x264
public:
    // XP2 declaration 0x242d270  stock global
    int DIPLOMACY_ADJACENT_EMPIRE_RANGE() const;
private:
    int m_DIPLOMACY_ALLIANCE_TIME_LIMIT;  // offset 0x268
public:
    // XP2 declaration 0x206dea0  stock global
    int DIPLOMACY_ALLIANCE_TIME_LIMIT() const;
private:
    int m_DIPLOMACY_DECLARED_FRIENDSHIP_TIME_LIMIT;  // offset 0x26c
public:
    // XP2 declaration 0x29880f0  stock global
    int DIPLOMACY_DECLARED_FRIENDSHIP_TIME_LIMIT() const;
private:
    int m_DIPLOMACY_DEFENSIVE_PACT_TIME_LIMIT;  // offset 0x270
public:
    // No separate body
    int DIPLOMACY_DEFENSIVE_PACT_TIME_LIMIT() const;
private:
    int m_DIPLOMACY_DENOUNCE_TIME_LIMIT;  // offset 0x274
public:
    // XP2 declaration 0x27474e0  stock global
    int DIPLOMACY_DENOUNCE_TIME_LIMIT() const;
private:
    int m_DIPLOMACY_DENOUNCE_WAR_DELAY;  // offset 0x278
public:
    // XP2 declaration 0x2ab6d80  stock global
    int DIPLOMACY_DENOUNCE_WAR_DELAY() const;
private:
    int m_DIPLOMACY_EARLIEST_MAJOR_DOW_TURN;  // offset 0x27c
public:
    // XP2 declaration 0x2ab6d70  stock global
    int DIPLOMACY_EARLIEST_MAJOR_DOW_TURN() const;
private:
    int m_DIPLOMACY_FIRST_MEET_HOSPITALITY_DISTANCE;  // offset 0x280
public:
    // XP2 declaration 0x2b536e0  stock global
    int DIPLOMACY_FIRST_MEET_HOSPITALITY_DISTANCE() const;
private:
    int m_DIPLOMACY_MAXIMUM_LOPSIDED_DEAL_MODIFIER;  // offset 0x284
public:
    // XP2 declaration 0x2adcd80  stock global
    int DIPLOMACY_MAXIMUM_LOPSIDED_DEAL_MODIFIER() const;
private:
    int m_DIPLOMACY_PEACE_MIN_TURNS;  // offset 0x288
public:
    // XP2 declaration 0x27474d0  stock global
    int DIPLOMACY_PEACE_MIN_TURNS() const;
private:
    int m_DIPLOMACY_RESEARCH_AGREEMENT_BEAKER_PERCENTAGE;  // offset 0x28c
public:
    // XP2 declaration 0x2ab7350
    int DIPLOMACY_RESEARCH_AGREEMENT_BEAKER_PERCENTAGE() const;
private:
    int m_DIPLOMACY_SIGNIFICANTLY_LOPSIDED_DEAL;  // offset 0x290
public:
    // XP2 declaration 0x2c76230  stock global
    int DIPLOMACY_SIGNIFICANTLY_LOPSIDED_DEAL() const;
private:
    int m_DIPLOMACY_VISIBILITY_TO_SEE_THREAT;  // offset 0x294
public:
    // XP2 declaration 0x206e1f0
    int DIPLOMACY_VISIBILITY_TO_SEE_THREAT() const;
private:
    int m_DIPLOMACY_VISIBILITY_TO_SEE_TRUST;  // offset 0x298
public:
    // XP2 declaration 0x206e210
    int DIPLOMACY_VISIBILITY_TO_SEE_TRUST() const;
private:
    bool m_DIPLOMACY_WAR_LAST_FOREVER;  // offset 0x29c
public:
    // XP2 declaration 0x2ab6de0  stock global
    bool DIPLOMACY_WAR_LAST_FOREVER() const;
private:
    int m_DIPLOMACY_WAR_MIN_TURNS;  // offset 0x2a0
public:
    // XP2 declaration 0x2ab6df0  stock global
    int DIPLOMACY_WAR_MIN_TURNS() const;
private:
    int m_DIPLOMACY_WARMONGER_POINT_PERCENT_DECAY;  // offset 0x2a4
public:
    // No separate body
    int DIPLOMACY_WARMONGER_POINT_PERCENT_DECAY() const;
private:
    int m_DIPLOMATIC_VICTORY_POINTS_REQUIRED;  // offset 0x2a8
    int m_DISTRICT_POPULATION_REQUIRED_PER;  // offset 0x2ac
public:
    // XP2 declaration 0x285fce0  stock global
    int DISTRICT_POPULATION_REQUIRED_PER() const;
private:
    int m_DROUGHT_FOOD_LOSS_PER_TILE;  // offset 0x2b0
public:
    // XP2 declaration 0x2bf6b90  stock global
    int DROUGHT_FOOD_LOSS_PER_TILE() const;
private:
    int m_EMERGENCY_FAVOR;  // offset 0x2b4
public:
    // XP2 declaration 0x2be5c50
    int EMERGENCY_FAVOR() const;
private:
    int m_EMERGENCY_GOLD_PER_MEMBER_PER_ERA;  // offset 0x2b8
public:
    // XP2 declaration 0x2be5c40
    int EMERGENCY_GOLD_PER_MEMBER_PER_ERA() const;
private:
    int m_ESPIONAGE_BONUS_GAIN_SOURCES;  // offset 0x2bc
public:
    // XP2 declaration 0x2bea370  stock global
    int ESPIONAGE_BONUS_GAIN_SOURCES() const;
private:
    int m_ESPIONAGE_ESCAPE_BASE_CHANCE;  // offset 0x2c0
    int m_ESPIONAGE_ESCAPE_COUNTERSPY_LEVEL_MODIFIER;  // offset 0x2c4
    int m_ESPIONAGE_ESCAPE_LEVEL_BOOST;  // offset 0x2c8
    int m_ESPIONAGE_ESCAPE_POLICE_CORRECT_MODIFIER;  // offset 0x2cc
    int m_ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED;  // offset 0x2d0
    int m_ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED;  // offset 0x2d4
    int m_ESPIONAGE_FOMENT_UNREST_BASE_IDENTITY_CHANGE;  // offset 0x2d8
    int m_ESPIONAGE_FOMENT_UNREST_BASE_LOYALTY_CHANGE;  // offset 0x2dc
    int m_ESPIONAGE_FOMENT_UNREST_LEVEL_IDENTITY_CHANGE;  // offset 0x2e0
    int m_ESPIONAGE_FOMENT_UNREST_LEVEL_LOYALTY_CHANGE;  // offset 0x2e4
    int m_ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER;  // offset 0x2e8
public:
    // XP2 declaration 0x2af4df0  stock global
    int ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER() const;
private:
    int m_ESPIONAGE_MAX_LEVEL;  // offset 0x2ec
public:
    // XP2 declaration 0x2bea340  stock global
    int ESPIONAGE_MAX_LEVEL() const;
private:
    int m_ESPIONAGE_MISSION_LENGTH_REDUCTION_CULTURAL_DOMINANCE;  // offset 0x2f0
public:
    // XP2 declaration 0x2bea150  stock global
    int ESPIONAGE_MISSION_LENGTH_REDUCTION_CULTURAL_DOMINANCE() const;
private:
    int m_ESPIONAGE_NEUTRALIZE_GOVERNOR_BASE_TURNS;  // offset 0x2f4
    int m_EXPERIENCE_ACTIVATE_GOODY_HUT;  // offset 0x2f8
public:
    // XP2 declaration 0x2b07d30  stock global
    int EXPERIENCE_ACTIVATE_GOODY_HUT() const;
private:
    int m_EXPERIENCE_BARB_SOFT_CAP;  // offset 0x2fc
public:
    // XP2 declaration 0x2be21e0  stock global
    int EXPERIENCE_BARB_SOFT_CAP() const;
private:
    int m_EXPERIENCE_CITY_CAPTURED;  // offset 0x300
public:
    // XP2 declaration 0x2be2200  stock global
    int EXPERIENCE_CITY_CAPTURED() const;
private:
    int m_EXPERIENCE_COMBAT_ATTACKER_BONUS;  // offset 0x304
public:
    // XP2 declaration 0x2be2250  stock global
    int EXPERIENCE_COMBAT_ATTACKER_BONUS() const;
private:
    int m_EXPERIENCE_COMBAT_RANGED;  // offset 0x308
public:
    // XP2 declaration 0x2be2240  stock global
    int EXPERIENCE_COMBAT_RANGED() const;
private:
    int m_EXPERIENCE_DISTRICT_VS_UNIT;  // offset 0x30c
public:
    // XP2 declaration 0x2be21f0  stock global
    int EXPERIENCE_DISTRICT_VS_UNIT() const;
private:
    int m_EXPERIENCE_KILL_BONUS;  // offset 0x310
public:
    // XP2 declaration 0x2be2230  stock global
    int EXPERIENCE_KILL_BONUS() const;
private:
    int m_EXPERIENCE_MAX_BARB_LEVEL;  // offset 0x314
public:
    // XP2 declaration 0x2be21d0  stock global
    int EXPERIENCE_MAX_BARB_LEVEL() const;
private:
    int m_EXPERIENCE_MAX_LEVEL;  // offset 0x318
public:
    // No separate body
    int EXPERIENCE_MAX_LEVEL() const;
private:
    int m_EXPERIENCE_MAXIMUM_ONE_COMBAT;  // offset 0x31c
public:
    // XP2 declaration 0x2be2260  stock global
    int EXPERIENCE_MAXIMUM_ONE_COMBAT() const;
private:
    int m_EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER;  // offset 0x320
public:
    // XP2 declaration 0x2c19280  stock global
    int EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER() const;
private:
    int m_EXPERIENCE_NOT_COMBAT_RANGED;  // offset 0x324
public:
    // XP2 declaration 0x2be2220  stock global
    int EXPERIENCE_NOT_COMBAT_RANGED() const;
private:
    int m_EXPERIENCE_PROMOTE_HEALED;  // offset 0x328
public:
    // XP2 declaration 0x21d6330  stock global
    int EXPERIENCE_PROMOTE_HEALED() const;
private:
    int m_EXPERIENCE_RETRAIN_HEALED;  // offset 0x32c
public:
    // No separate body
    int EXPERIENCE_RETRAIN_HEALED() const;
private:
    int m_EXPERIENCE_REVEAL_NATURAL_WONDER;  // offset 0x330
public:
    // XP2 declaration 0x2c48080  stock global
    int EXPERIENCE_REVEAL_NATURAL_WONDER() const;
private:
    int m_EXPERIENCE_UNIT_VS_DISTRICT_NOT_CITY_CAPTURED;  // offset 0x334
public:
    // XP2 declaration 0x2be2210  stock global
    int EXPERIENCE_UNIT_VS_DISTRICT_NOT_CITY_CAPTURED() const;
private:
    float m_FAITH_PER_UNUSED_GREAT_PERSON_POINT;  // offset 0x338
public:
    // XP2 declaration 0x2b14700  stock global
    float FAITH_PER_UNUSED_GREAT_PERSON_POINT() const;
private:
    int m_FAVOR_CO2_DIVISOR;  // offset 0x33c
public:
    // XP2 declaration 0x2c4f090  stock global
    int FAVOR_CO2_DIVISOR() const;
private:
    int m_FAVOR_CO2_MAXIMUM;  // offset 0x340
public:
    // XP2 declaration 0x2c4f0b0  stock global
    int FAVOR_CO2_MAXIMUM() const;
private:
    int m_FAVOR_CO2_MINIMUM;  // offset 0x344
public:
    // XP2 declaration 0x2c4f0a0  stock global
    int FAVOR_CO2_MINIMUM() const;
private:
    int m_FAVOR_COST_FOR_EMERGENCY;  // offset 0x348
public:
    // XP2 declaration 0x203b5c0  stock global
    int FAVOR_COST_FOR_EMERGENCY() const;
private:
    int m_FAVOR_COST_FOR_REQUEST;  // offset 0x34c
public:
    // No separate body
    int FAVOR_COST_FOR_REQUEST() const;
private:
    int m_FAVOR_FOR_LIBERATE_CITY_STATE;  // offset 0x350
public:
    // XP2 declaration 0x2ab7800  stock global
    int FAVOR_FOR_LIBERATE_CITY_STATE() const;
private:
    int m_FAVOR_FOR_LIBERATE_PLAYER_CITY;  // offset 0x354
public:
    // XP2 declaration 0x2ab77b0  stock global
    int FAVOR_FOR_LIBERATE_PLAYER_CITY() const;
private:
    int m_FAVOR_FOR_REVIVE_PLAYER;  // offset 0x358
public:
    // XP2 declaration 0x2ab77c0  stock global
    int FAVOR_FOR_REVIVE_PLAYER() const;
private:
    int m_FAVOR_GRIEVANCES_DIVISOR;  // offset 0x35c
public:
    // XP2 declaration 0x2c4f060  stock global
    int FAVOR_GRIEVANCES_DIVISOR() const;
private:
    int m_FAVOR_GRIEVANCES_MAXIMUM;  // offset 0x360
public:
    // XP2 declaration 0x2c4f080  stock global
    int FAVOR_GRIEVANCES_MAXIMUM() const;
private:
    int m_FAVOR_GRIEVANCES_MINIMUM;  // offset 0x364
public:
    // XP2 declaration 0x2c4f070  stock global
    int FAVOR_GRIEVANCES_MINIMUM() const;
private:
    int m_FAVOR_GRIEVANCES_START;  // offset 0x368
public:
    // XP2 declaration 0x2c4f050  stock global
    int FAVOR_GRIEVANCES_START() const;
private:
    int m_FAVOR_PER_OWNED_ORIGINAL_CAPITAL;  // offset 0x36c
public:
    // XP2 declaration 0x2c4f0c0  stock global
    int FAVOR_PER_OWNED_ORIGINAL_CAPITAL() const;
private:
    int m_FORTIFY_BONUS_PER_TURN;  // offset 0x370
public:
    // XP2 declaration 0x2be2320  stock global
    int FORTIFY_BONUS_PER_TURN() const;
private:
    int m_FORTIFY_TURN_MAX;  // offset 0x374
public:
    // XP2 declaration 0x2c1c170  stock global
    int FORTIFY_TURN_MAX() const;
private:
    int m_FRESH_WATER_FERTILITY;  // offset 0x378
public:
    // XP2 declaration 0x2d12e30  stock global
    int FRESH_WATER_FERTILITY() const;
private:
    int m_GAME_COST_ESCALATION;  // offset 0x37c
public:
    // XP2 declaration 0x21d67d0  stock global
    int GAME_COST_ESCALATION() const;
private:
    int m_GOLD_EQUIVALENT_OTHER_YIELDS;  // offset 0x380
public:
    // XP2 declaration 0x2a81330  stock global
    int GOLD_EQUIVALENT_OTHER_YIELDS() const;
private:
    int m_GOLD_INTEREST_MAX_PER_TURN;  // offset 0x384
public:
    // XP2 declaration 0x2b9c980  stock global
    int GOLD_INTEREST_MAX_PER_TURN() const;
private:
    int m_GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE;  // offset 0x388
public:
    // XP2 declaration 0x2b9ca20  stock global
    int GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE() const;
private:
    int m_GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE;  // offset 0x38c
public:
    // XP2 declaration 0x2b9ca40  stock global
    int GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE() const;
private:
    int m_GOLD_NEGATIVE_BALANCE_SUBSEQUENT_AMENITY_LOSS;  // offset 0x390
public:
    // XP2 declaration 0x2b9ca30  stock global
    int GOLD_NEGATIVE_BALANCE_SUBSEQUENT_AMENITY_LOSS() const;
private:
    int m_GOLD_NEGATIVE_BALANCE_SUBSEQUENT_DISBAND_UNIT;  // offset 0x394
public:
    // XP2 declaration 0x2b9ca50  stock global
    int GOLD_NEGATIVE_BALANCE_SUBSEQUENT_DISBAND_UNIT() const;
private:
    int m_GOLD_PERCENTAGE_YIELD_PER_UNASSIGNED_POP;  // offset 0x398
public:
    // XP2 declaration 0x289c480  stock global
    int GOLD_PERCENTAGE_YIELD_PER_UNASSIGNED_POP() const;
private:
    int m_GOLD_PURCHASE_MULTIPLIER;  // offset 0x39c
public:
    // XP2 declaration 0x2be5950  stock global
    int GOLD_PURCHASE_MULTIPLIER() const;
private:
    int m_GOLDEN_AGE_SCORE_BASE_THRESHOLD;  // offset 0x3a0
public:
    // XP2 declaration 0x299d820  stock global
    int GOLDEN_AGE_SCORE_BASE_THRESHOLD() const;
private:
    bool m_GOVERNMENT_ALLOW_EMPTY_POLICY_SLOTS;  // offset 0x3a4
    int m_GOVERNMENT_BASE_ANARCHY_TURNS;  // offset 0x3a8
public:
    // XP2 declaration 0x2a80f90  stock global
    int GOVERNMENT_BASE_ANARCHY_TURNS() const;
private:
    bool m_GOVERNMENT_UNLOCK_WITH_FAITH;  // offset 0x3ac
    int m_GOVERNOR_BASE_TURNS_TO_ESTABLISH;  // offset 0x3b0
public:
    // XP2 declaration 0x2b0db20  stock global
    int GOVERNOR_BASE_TURNS_TO_ESTABLISH() const;
private:
    int m_GREATWORK_ART_LOCK_TIME;  // offset 0x3b4
public:
    // No separate body
    int GREATWORK_ART_LOCK_TIME() const;
private:
    int m_GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE;  // offset 0x3b8
public:
    // XP2 declaration 0x2ab88e0  stock global
    int GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE() const;
private:
    int m_GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST;  // offset 0x3bc
public:
    // XP2 declaration 0x2ab7430  stock global
    int GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST() const;
private:
    int m_GRIEVANCES_FOR_DENOUNCEMENT;  // offset 0x3c0
public:
    // XP2 declaration 0x2ab7340  stock global
    int GRIEVANCES_FOR_DENOUNCEMENT() const;
private:
    int m_GRIEVANCES_HAVE_ENVOYS_CITY_STATE_DOW;  // offset 0x3c4
public:
    // XP2 declaration 0x2ab77a0  stock global
    int GRIEVANCES_HAVE_ENVOYS_CITY_STATE_DOW() const;
private:
    int m_GRIEVANCES_POSSESS_CAPITAL_PER_TURN;  // offset 0x3c8
public:
    // XP2 declaration 0x29889f0  stock global
    int GRIEVANCES_POSSESS_CAPITAL_PER_TURN() const;
private:
    int m_GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN;  // offset 0x3cc
public:
    // XP2 declaration 0x2988a00  stock global
    int GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN() const;
private:
    int m_GRIEVANCES_SUZERAIN_CITY_STATE_DOW;  // offset 0x3d0
public:
    // XP2 declaration 0x2ab7790  stock global
    int GRIEVANCES_SUZERAIN_CITY_STATE_DOW() const;
private:
    int m_HARVEST_IMPROVED_DEGRADATION;  // offset 0x3d4
public:
    // XP2 declaration 0x2be5960  stock global
    int HARVEST_IMPROVED_DEGRADATION() const;
private:
    int m_HARVEST_PILLAGED_DEGRADATION;  // offset 0x3d8
public:
    // XP2 declaration 0x2be5970  stock global
    int HARVEST_PILLAGED_DEGRADATION() const;
private:
    int m_HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD;  // offset 0x3dc
public:
    // XP2 declaration 0x269eeb0
    int HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD() const;
private:
    int m_HERO_AI_DISCOVERY_MIN_TURN_STANDARD;  // offset 0x3e0
public:
    // XP2 declaration 0x269ede0
    int HERO_AI_DISCOVERY_MIN_TURN_STANDARD() const;
private:
    int m_HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD;  // offset 0x3e4
public:
    // XP2 declaration 0x269edf0
    int HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD() const;
private:
    int m_HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE;  // offset 0x3e8
public:
    // XP2 declaration 0x269ee20
    int HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE() const;
private:
    int m_HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN;  // offset 0x3ec
public:
    // XP2 declaration 0x269ee10
    int HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN() const;
private:
    int m_HERO_DISCOVER_CHANCE_GOODY_HUT;  // offset 0x3f0
public:
    // XP2 declaration 0x269ee00
    int HERO_DISCOVER_CHANCE_GOODY_HUT() const;
private:
    int m_HERO_DISCOVER_CHANCE_NATURAL_WONDER;  // offset 0x3f4
public:
    // XP2 declaration 0x269ee40
    int HERO_DISCOVER_CHANCE_NATURAL_WONDER() const;
private:
    int m_HERO_DISCOVER_CHANCE_NEW_CONTINENT;  // offset 0x3f8
public:
    // XP2 declaration 0x269ee30
    int HERO_DISCOVER_CHANCE_NEW_CONTINENT() const;
private:
    int m_HERO_LOST_CLAIM_SALVAGE_PERCENT;  // offset 0x3fc
public:
    // XP2 declaration 0x265b150
    int HERO_LOST_CLAIM_SALVAGE_PERCENT() const;
private:
    int m_HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD;  // offset 0x400
public:
    // XP2 declaration 0x265a600
    int HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD() const;
private:
    int m_ICE_TILES_PERCENT;  // offset 0x404
public:
    // No separate body
    int ICE_TILES_PERCENT() const;
private:
    int m_IDENTITY_PER_TURN_FROM_CITY_STATES;  // offset 0x408
public:
    // XP2 declaration 0x28790c0  stock global
    int IDENTITY_PER_TURN_FROM_CITY_STATES() const;
private:
    int m_IDENTITY_PER_TURN_FROM_FREE_CITIES;  // offset 0x40c
public:
    // XP2 declaration 0x28790b0  stock global
    int IDENTITY_PER_TURN_FROM_FREE_CITIES() const;
private:
    int m_IDENTITY_PER_TURN_FROM_HIGHEST_INFLUENCE_TOKENS_PER_TOKEN;  // offset 0x410
public:
    // XP2 declaration 0x2879080  stock global
    int IDENTITY_PER_TURN_FROM_HIGHEST_INFLUENCE_TOKENS_PER_TOKEN() const;
private:
    int m_IDENTITY_PER_TURN_FROM_MARTIAL_LAW;  // offset 0x414
public:
    // XP2 declaration 0x2879000  stock global
    int IDENTITY_PER_TURN_FROM_MARTIAL_LAW() const;
private:
    int m_IDENTITY_PER_TURN_FROM_OCCUPATION_MAX;  // offset 0x418
public:
    // XP2 declaration 0x2879040  stock global
    int IDENTITY_PER_TURN_FROM_OCCUPATION_MAX() const;
private:
    int m_IDENTITY_PER_TURN_FROM_OCCUPATION_MIN;  // offset 0x41c
public:
    // XP2 declaration 0x2879030  stock global
    int IDENTITY_PER_TURN_FROM_OCCUPATION_MIN() const;
private:
    int m_IDENTITY_PER_TURN_FROM_OCCUPATION_MULTIPLIER;  // offset 0x420
public:
    // XP2 declaration 0x2879020  stock global
    int IDENTITY_PER_TURN_FROM_OCCUPATION_MULTIPLIER() const;
private:
    int m_IDENTITY_PER_TURN_FROM_ORIGINAL_OWNER_ON_FREE_CITY;  // offset 0x424
public:
    // XP2 declaration 0x2879090  stock global
    int IDENTITY_PER_TURN_FROM_ORIGINAL_OWNER_ON_FREE_CITY() const;
private:
    int m_IDENTITY_PER_TURN_FROM_OWNER_BEFORE_OCCUPATION_ON_FREE_CITY;  // offset 0x428
public:
    // XP2 declaration 0x28790a0  stock global
    int IDENTITY_PER_TURN_FROM_OWNER_BEFORE_OCCUPATION_ON_FREE_CITY() const;
private:
    int m_IDENTITY_PER_TURN_FROM_RELIGION_MATCHING_FOUNDED;  // offset 0x42c
public:
    // XP2 declaration 0x2879060  stock global
    int IDENTITY_PER_TURN_FROM_RELIGION_MATCHING_FOUNDED() const;
private:
    int m_IDENTITY_PER_TURN_FROM_RELIGION_MISMATCHING_FOUNDED;  // offset 0x430
public:
    // XP2 declaration 0x2879070  stock global
    int IDENTITY_PER_TURN_FROM_RELIGION_MISMATCHING_FOUNDED() const;
private:
    int m_IDENTITY_PER_TURN_FROM_STARVATION;  // offset 0x434
public:
    // XP2 declaration 0x2879050  stock global
    int IDENTITY_PER_TURN_FROM_STARVATION() const;
private:
    int m_INDUSTRY_NUM_REQUIRED_RESOURCES;  // offset 0x438
public:
    // XP2 declaration 0x264cac0
    int INDUSTRY_NUM_REQUIRED_RESOURCES() const;
private:
    int m_INFLUENCE_TOKENS_FREE_FOR_FIRST_PLAYER_MEET;  // offset 0x43c
public:
    // XP2 declaration 0x2b25ad0  stock global
    int INFLUENCE_TOKENS_FREE_FOR_FIRST_PLAYER_MEET() const;
private:
    int m_INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN;  // offset 0x440
public:
    // XP2 declaration 0x2b25cb0  stock global
    int INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN() const;
private:
    int m_LAKE_MAX_AREA_SIZE;  // offset 0x444
public:
    // XP2 declaration 0x2d027c0  stock global
    int LAKE_MAX_AREA_SIZE() const;
private:
    int m_LAKE_PLOT_RANDOM;  // offset 0x448
public:
    // No separate body
    int LAKE_PLOT_RANDOM() const;
private:
    int m_LEVY_MILITARY_PERCENT_OF_UNIT_PURCHASE_COST;  // offset 0x44c
public:
    // XP2 declaration 0x2b25860  stock global
    int LEVY_MILITARY_PERCENT_OF_UNIT_PURCHASE_COST() const;
private:
    int m_LEVY_MILITARY_TURN_DURATION;  // offset 0x450
public:
    // XP2 declaration 0x214f130  stock global
    int LEVY_MILITARY_TURN_DURATION() const;
private:
    int m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT;  // offset 0x454
public:
    // XP2 declaration 0x2878d70  stock global
    int LOYALTY_AFTER_TRANSFERRED_BY_COMBAT() const;
private:
    int m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_ORIGINAL_OWNER;  // offset 0x458
public:
    // XP2 declaration 0x2878d50  stock global
    int LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_ORIGINAL_OWNER() const;
private:
    int m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_OWNER_BEFORE_OCCUPATION;  // offset 0x45c
public:
    // XP2 declaration 0x2878d60  stock global
    int LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_OWNER_BEFORE_OCCUPATION() const;
private:
    int m_LOYALTY_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY;  // offset 0x460
public:
    // XP2 declaration 0x2878d90  stock global
    int LOYALTY_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY() const;
private:
    int m_LOYALTY_AFTER_TRANSFERRED_BY_LIBERATION;  // offset 0x464
public:
    // XP2 declaration 0x2878d80  stock global
    int LOYALTY_AFTER_TRANSFERRED_BY_LIBERATION() const;
private:
    int m_LOYALTY_FROM_EXCESS_SCORE_DIVISOR;  // offset 0x468
public:
    // No separate body
    int LOYALTY_FROM_EXCESS_SCORE_DIVISOR() const;
private:
    float m_LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER;  // offset 0x46c
public:
    // XP2 declaration 0x2a6c660  stock global
    float LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER() const;
private:
    int m_LOYALTY_MAXIMUM;  // offset 0x470
public:
    // XP2 declaration 0x24298a0  stock global
    int LOYALTY_MAXIMUM() const;
private:
    int m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY;  // offset 0x474
public:
    // XP2 declaration 0x21d66b0  stock global
    int LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY() const;
private:
    float m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_RATIO;  // offset 0x478
public:
    // XP2 declaration 0x2878f90  stock global
    float LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_RATIO() const;
private:
    int m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_LOYALTY;  // offset 0x47c
public:
    // XP2 declaration 0x2878f80  stock global
    int LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_LOYALTY() const;
private:
    float m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_RATIO;  // offset 0x480
public:
    // XP2 declaration 0x2878fa0  stock global
    float LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_RATIO() const;
private:
    int m_LOYALTY_START;  // offset 0x484
public:
    // XP2 declaration 0x2878ca0  stock global
    int LOYALTY_START() const;
private:
    int m_LUXURY_HAPPINESS_LOSS_PER_ERA;  // offset 0x488
public:
    // XP2 declaration 0x2be57f0  stock global
    int LUXURY_HAPPINESS_LOSS_PER_ERA() const;
private:
    int m_LUXURY_HAPPINESS_MINIMUM;  // offset 0x48c
public:
    // XP2 declaration 0x2be57e0  stock global
    int LUXURY_HAPPINESS_MINIMUM() const;
private:
    int m_LUXURY_RESOURCE_FERTILITY;  // offset 0x490
public:
    // XP2 declaration 0x2d12e40  stock global
    int LUXURY_RESOURCE_FERTILITY() const;
private:
    int m_MAP_MAX_FLOODPLAIN_SIZE;  // offset 0x494
public:
    // No separate body
    int MAP_MAX_FLOODPLAIN_SIZE() const;
private:
    int m_MAP_MIN_FLOODPLAIN_SIZE;  // offset 0x498
public:
    // No separate body
    int MAP_MIN_FLOODPLAIN_SIZE() const;
private:
    int m_MAX_GOVERNOR_APPOINTMENTS;  // offset 0x49c
public:
    // XP2 declaration 0x2b0d570  stock global
    int MAX_GOVERNOR_APPOINTMENTS() const;
private:
    float m_MAYHEM_BUILDING_PILLAGED;  // offset 0x4a0
public:
    // XP2 declaration 0x2100ad0
    float MAYHEM_BUILDING_PILLAGED() const;
private:
    int m_MAYHEM_CAPTURE_CIVILIAN;  // offset 0x4a4
public:
    // XP2 declaration 0x2100b00
    int MAYHEM_CAPTURE_CIVILIAN() const;
private:
    float m_MAYHEM_CITY_DEATH;  // offset 0x4a8
public:
    // XP2 declaration 0x2100a50
    float MAYHEM_CITY_DEATH() const;
private:
    float m_MAYHEM_CITY_DEATH_WITH_BARBARIANS;  // offset 0x4ac
public:
    // XP2 declaration 0x2100a70
    float MAYHEM_CITY_DEATH_WITH_BARBARIANS() const;
private:
    int m_MAYHEM_DECLARATION_OF_WAR;  // offset 0x4b0
public:
    // XP2 declaration 0x2100aa0
    int MAYHEM_DECLARATION_OF_WAR() const;
private:
    int m_MAYHEM_DENOUNCEMENT;  // offset 0x4b4
public:
    // XP2 declaration 0x2100af0
    int MAYHEM_DENOUNCEMENT() const;
private:
    float m_MAYHEM_DISTRICT_DEATH;  // offset 0x4b8
public:
    // XP2 declaration 0x2100a60
    float MAYHEM_DISTRICT_DEATH() const;
private:
    float m_MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS;  // offset 0x4bc
public:
    // XP2 declaration 0x2100a80
    float MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS() const;
private:
    float m_MAYHEM_DISTRICT_PILLAGED;  // offset 0x4c0
public:
    // No separate body
    float MAYHEM_DISTRICT_PILLAGED() const;
private:
    float m_MAYHEM_IMPROVEMENT_PILLAGED;  // offset 0x4c4
public:
    // XP2 declaration 0x2100ae0
    float MAYHEM_IMPROVEMENT_PILLAGED() const;
private:
    float m_MAYHEM_NUCLEAR_LAUNCH;  // offset 0x4c8
public:
    // XP2 declaration 0x2100a90
    float MAYHEM_NUCLEAR_LAUNCH() const;
private:
    int m_MAYHEM_PEACE;  // offset 0x4cc
public:
    // XP2 declaration 0x2100ac0
    int MAYHEM_PEACE() const;
private:
    float m_MAYHEM_PLAYER_DESTROYED;  // offset 0x4d0
public:
    // XP2 declaration 0x2100ab0
    float MAYHEM_PLAYER_DESTROYED() const;
private:
    float m_MAYHEM_UNIT_COMBAT;  // offset 0x4d4
public:
    // XP2 declaration 0x21009c0
    float MAYHEM_UNIT_COMBAT() const;
private:
    float m_MAYHEM_UNIT_COMBAT_WITH_BARBARIANS;  // offset 0x4d8
public:
    // XP2 declaration 0x2100a20
    float MAYHEM_UNIT_COMBAT_WITH_BARBARIANS() const;
private:
    float m_MAYHEM_UNIT_DEATH;  // offset 0x4dc
public:
    // XP2 declaration 0x2100a30
    float MAYHEM_UNIT_DEATH() const;
private:
    float m_MAYHEM_UNIT_DEATH_WITH_BARBARIANS;  // offset 0x4e0
public:
    // XP2 declaration 0x2100a40
    float MAYHEM_UNIT_DEATH_WITH_BARBARIANS() const;
private:
    int m_MONOPOLY_GOLD_BASE_AMOUNT;  // offset 0x4e4
public:
    // XP2 declaration 0x264cf40
    int MONOPOLY_GOLD_BASE_AMOUNT() const;
private:
    int m_MONOPOLY_GOLD_FROM_FOREIGN_TRADE;  // offset 0x4e8
public:
    // XP2 declaration 0x264cf90
    int MONOPOLY_GOLD_FROM_FOREIGN_TRADE() const;
private:
    int m_MONOPOLY_GOLD_MAX_AMOUNT;  // offset 0x4ec
public:
    // XP2 declaration 0x264cf80
    int MONOPOLY_GOLD_MAX_AMOUNT() const;
private:
    int m_MONOPOLY_GOLD_MED_AMOUNT;  // offset 0x4f0
public:
    // XP2 declaration 0x264cf60
    int MONOPOLY_GOLD_MED_AMOUNT() const;
private:
    int m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE;  // offset 0x4f4
public:
    // XP2 declaration 0x21d6880
    int MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE() const;
private:
    int m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MAX;  // offset 0x4f8
public:
    // XP2 declaration 0x264cf70
    int MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MAX() const;
private:
    int m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MED;  // offset 0x4fc
public:
    // XP2 declaration 0x264cf50
    int MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MED() const;
private:
    int m_MOUNTAIN_ADJACENT_FERTILITY;  // offset 0x500
public:
    // XP2 declaration 0x2d12e50  stock global
    int MOUNTAIN_ADJACENT_FERTILITY() const;
private:
    int m_MOVEMENT_EMBARK_COST;  // offset 0x504
public:
    // XP2 declaration 0x2beefc0  stock global
    int MOVEMENT_EMBARK_COST() const;
private:
    int m_MOVEMENT_PORTAL_COST;  // offset 0x508
public:
    // XP2 declaration 0x2beef90  stock global
    int MOVEMENT_PORTAL_COST() const;
private:
    int m_MOVEMENT_RIVER_COST;  // offset 0x50c
public:
    // XP2 declaration 0x2beef80  stock global
    int MOVEMENT_RIVER_COST() const;
private:
    int m_MOVEMENT_WHILE_EMBARKED_BASE;  // offset 0x510
public:
    // XP2 declaration 0x2c2c370  stock global
    int MOVEMENT_WHILE_EMBARKED_BASE() const;
private:
    int m_NATIONAL_PARK_AMENITIES_OWNING_CITY;  // offset 0x514
public:
    // XP2 declaration 0x21d6500  stock global
    int NATIONAL_PARK_AMENITIES_OWNING_CITY() const;
private:
    int m_NATIONAL_PARK_GOLD_YIELD_PER_TOURISM;  // offset 0x518
public:
    // XP2 declaration 0x2b9c890  stock global
    int NATIONAL_PARK_GOLD_YIELD_PER_TOURISM() const;
private:
    int m_NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES;  // offset 0x51c
public:
    // XP2 declaration 0x2a092c0  stock global
    int NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES() const;
private:
    int m_NATURAL_WONDER_ADJACENT_FERTILITY;  // offset 0x520
public:
    // XP2 declaration 0x2d12e60  stock global
    int NATURAL_WONDER_ADJACENT_FERTILITY() const;
private:
    int m_NEXT_ERA_TURN_COUNTDOWN;  // offset 0x524
public:
    // XP2 declaration 0x299de50  stock global
    int NEXT_ERA_TURN_COUNTDOWN() const;
private:
    int m_OCEAN_MIN_WATER_SIZE;  // offset 0x528
public:
    // XP2 declaration 0x2bcadb0  stock global
    int OCEAN_MIN_WATER_SIZE() const;
private:
    int m_OWNER_IDENTITY_PERCENT_LOST_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY;  // offset 0x52c
public:
    // No separate body
    int OWNER_IDENTITY_PERCENT_LOST_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY() const;
private:
    int m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_DOMESTIC_CITY;  // offset 0x530
public:
    // XP2 declaration 0x2878fb0  stock global
    int OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_DOMESTIC_CITY() const;
private:
    int m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_FOREIGN_CITY;  // offset 0x534
public:
    // XP2 declaration 0x2879170  stock global
    int OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_FOREIGN_CITY() const;
private:
    int m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_DOMESTIC_CITY;  // offset 0x538
public:
    // XP2 declaration 0x2878fc0  stock global
    int OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_DOMESTIC_CITY() const;
private:
    int m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_FOREIGN_CITY;  // offset 0x53c
public:
    // XP2 declaration 0x2879180  stock global
    int OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_FOREIGN_CITY() const;
private:
    int m_OWNERSHIP_IDENTITY_PRESSURE_FROM_POP_COUNT;  // offset 0x540
public:
    // No separate body
    int OWNERSHIP_IDENTITY_PRESSURE_FROM_POP_COUNT() const;
private:
    int m_OWNERSHIP_IDENTITY_PRESSURE_TILE_RADIUS;  // offset 0x544
public:
    // No separate body
    int OWNERSHIP_IDENTITY_PRESSURE_TILE_RADIUS() const;
private:
    int m_PARADROP_LONG_RANGE;  // offset 0x548
public:
    // XP2 declaration 0x2d8de50  stock global
    int PARADROP_LONG_RANGE() const;
private:
    int m_PARADROP_SHORT_RANGE;  // offset 0x54c
public:
    // XP2 declaration 0x2d8de40  stock global
    int PARADROP_SHORT_RANGE() const;
private:
    int m_PILLAGE_ADVANCED_MOVEMENT_COST;  // offset 0x550
public:
    // XP2 declaration 0x2be2580  stock global
    int PILLAGE_ADVANCED_MOVEMENT_COST() const;
private:
    int m_PILLAGE_BUILDING_REPAIR_PERCENT;  // offset 0x554
public:
    // XP2 declaration 0x28607c0  stock global
    int PILLAGE_BUILDING_REPAIR_PERCENT() const;
private:
    int m_PILLAGE_MOVEMENT_COST;  // offset 0x558
public:
    // XP2 declaration 0x2be2590  stock global
    int PILLAGE_MOVEMENT_COST() const;
private:
    int m_PLOT_BUY_BASE_COST;  // offset 0x55c
public:
    // XP2 declaration 0x28897b0  stock global
    int PLOT_BUY_BASE_COST() const;
private:
    int m_PLOT_CONTAMINATION_DAMAGE_BASE;  // offset 0x560
public:
    // XP2 declaration 0x29aaad0  stock global
    int PLOT_CONTAMINATION_DAMAGE_BASE() const;
private:
    int m_PLOT_INFLUENCE_BASE_MULTIPLIER;  // offset 0x564
public:
    // No separate body
    int PLOT_INFLUENCE_BASE_MULTIPLIER() const;
private:
    int m_PLOT_INFLUENCE_DISTANCE_DIVISOR;  // offset 0x568
public:
    // XP2 declaration 0x28897a0  stock global
    int PLOT_INFLUENCE_DISTANCE_DIVISOR() const;
private:
    int m_PLOT_INFLUENCE_DISTANCE_MULTIPLIER;  // offset 0x56c
public:
    // XP2 declaration 0x28830d0  stock global
    int PLOT_INFLUENCE_DISTANCE_MULTIPLIER() const;
private:
    int m_PLOT_INFLUENCE_IMPROVEMENT_COST;  // offset 0x570
public:
    // XP2 declaration 0x2883100  stock global
    int PLOT_INFLUENCE_IMPROVEMENT_COST() const;
private:
    int m_PLOT_INFLUENCE_MAX_ACQUIRE_DISTANCE;  // offset 0x574
public:
    // XP2 declaration 0x28830c0  stock global
    int PLOT_INFLUENCE_MAX_ACQUIRE_DISTANCE() const;
private:
    int m_PLOT_INFLUENCE_NW_COST;  // offset 0x578
public:
    // XP2 declaration 0x2883120  stock global
    int PLOT_INFLUENCE_NW_COST() const;
private:
    int m_PLOT_INFLUENCE_RESOURCE_COST;  // offset 0x57c
public:
    // XP2 declaration 0x2883110  stock global
    int PLOT_INFLUENCE_RESOURCE_COST() const;
private:
    int m_PLOT_INFLUENCE_RING_COST;  // offset 0x580
public:
    // XP2 declaration 0x28830e0  stock global
    int PLOT_INFLUENCE_RING_COST() const;
private:
    int m_PLOT_INFLUENCE_WATER_COST;  // offset 0x584
public:
    // XP2 declaration 0x28830f0  stock global
    int PLOT_INFLUENCE_WATER_COST() const;
private:
    int m_PLOT_INFLUENCE_YIELD_POINT_COST;  // offset 0x588
public:
    // XP2 declaration 0x2883130  stock global
    int PLOT_INFLUENCE_YIELD_POINT_COST() const;
private:
    uint m_PLOT_UNIT_LIMIT;  // offset 0x58c
public:
    // XP2 declaration 0x2807b10  stock global
    uint PLOT_UNIT_LIMIT() const;
private:
    int m_PLOT_WATER_DAMAGE_BASE;  // offset 0x590
public:
    // XP2 declaration 0x2702d00  stock global
    int PLOT_WATER_DAMAGE_BASE() const;
private:
    int m_POLICY_COST_BASE;  // offset 0x594
public:
    // No separate body
    int POLICY_COST_BASE() const;
private:
    float m_POLICY_COST_EXPONENT;  // offset 0x598
public:
    // No separate body
    float POLICY_COST_EXPONENT() const;
private:
    int m_POLICY_COST_INCREASE_TO_BE_EXPONENTED;  // offset 0x59c
public:
    // No separate body
    int POLICY_COST_INCREASE_TO_BE_EXPONENTED() const;
private:
    int m_POLICY_COST_VISIBLE_DIVISOR;  // offset 0x5a0
public:
    // No separate body
    int POLICY_COST_VISIBLE_DIVISOR() const;
private:
    int m_POLICY_ENACTED_DISCOUNT;  // offset 0x5a4
public:
    // No separate body
    int POLICY_ENACTED_DISCOUNT() const;
private:
    bool m_POLICY_REQUIRE_CITIES;  // offset 0x5a8
    int m_POWER_MAX_PRODUCTION_MODIFIER_PENALTY;  // offset 0x5ac
public:
    // No separate body
    int POWER_MAX_PRODUCTION_MODIFIER_PENALTY() const;
private:
    int m_PURCHASE_DIVISOR;  // offset 0x5b0
public:
    // XP2 declaration 0x2889730  stock global
    int PURCHASE_DIVISOR() const;
private:
    int m_RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST;  // offset 0x5b4
public:
    // XP2 declaration 0x2dd94a0  stock global
    int RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST() const;
private:
    int m_RANDOM_EVENT_START_TURN;  // offset 0x5b8
public:
    // XP2 declaration 0x2a133b0  stock global
    int RANDOM_EVENT_START_TURN() const;
private:
    float m_REBELLION_CHANCE_PER_POINT;  // offset 0x5bc
public:
    // No separate body
    float REBELLION_CHANCE_PER_POINT() const;
private:
    int m_REBELLION_COOLDOWN_TURNS;  // offset 0x5c0
public:
    // No separate body
    int REBELLION_COOLDOWN_TURNS() const;
private:
    int m_RELIGION_HEALING_MULTIPLIER;  // offset 0x5c4
public:
    // XP2 declaration 0x2ae4710  stock global
    int RELIGION_HEALING_MULTIPLIER() const;
private:
    int m_RELIGION_INITIAL_BELIEFS;  // offset 0x5c8
public:
    // XP2 declaration 0x2d9f000  stock global
    int RELIGION_INITIAL_BELIEFS() const;
private:
    int m_RELIGION_PANTHEON_MIN_FAITH;  // offset 0x5cc
public:
    // XP2 declaration 0x2a179c0  stock global
    int RELIGION_PANTHEON_MIN_FAITH() const;
private:
    int m_RELIGION_SPREAD_ADJACENT_CITY_DISTANCE;  // offset 0x5d0
public:
    // XP2 declaration 0x2a17da0  stock global
    int RELIGION_SPREAD_ADJACENT_CITY_DISTANCE() const;
private:
    int m_RELIGION_SPREAD_ADJACENT_PER_TURN_PRESSURE;  // offset 0x5d4
public:
    // XP2 declaration 0x28c5320  stock global
    int RELIGION_SPREAD_ADJACENT_PER_TURN_PRESSURE() const;
private:
    int m_RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP;  // offset 0x5d8
public:
    // XP2 declaration 0x28c5300  stock global
    int RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP() const;
private:
    int m_RELIGION_SPREAD_COMBAT_VICTORY;  // offset 0x5dc
public:
    // XP2 declaration 0x2b625e0  stock global
    int RELIGION_SPREAD_COMBAT_VICTORY() const;
private:
    int m_RELIGION_SPREAD_HOLY_CITY_PRESSURE_MULTIPLIER;  // offset 0x5e0
public:
    // XP2 declaration 0x28c5350  stock global
    int RELIGION_SPREAD_HOLY_CITY_PRESSURE_MULTIPLIER() const;
private:
    int m_RELIGION_SPREAD_HOLY_CITY_PRESSURE_PER_POP;  // offset 0x5e4
public:
    // XP2 declaration 0x28c5310  stock global
    int RELIGION_SPREAD_HOLY_CITY_PRESSURE_PER_POP() const;
private:
    int m_RELIGION_SPREAD_HOLY_SITE_PRESSURE_MULTIPLIER;  // offset 0x5e8
public:
    // XP2 declaration 0x28c5360  stock global
    int RELIGION_SPREAD_HOLY_SITE_PRESSURE_MULTIPLIER() const;
private:
    int m_RELIGION_SPREAD_RANGE_COMBAT_VICTORY;  // offset 0x5ec
public:
    // XP2 declaration 0x2b624a0  stock global
    int RELIGION_SPREAD_RANGE_COMBAT_VICTORY() const;
private:
    int m_RELIGION_SPREAD_RANGE_UNIT_CAPTURE;  // offset 0x5f0
public:
    // XP2 declaration 0x2b625f0  stock global
    int RELIGION_SPREAD_RANGE_UNIT_CAPTURE() const;
private:
    int m_RELIGION_SPREAD_STRENGTH_MULTIPLIER;  // offset 0x5f4
public:
    // XP2 declaration 0x2dadad0
    int RELIGION_SPREAD_STRENGTH_MULTIPLIER() const;
private:
    float m_RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_DESTINATION;  // offset 0x5f8
public:
    // XP2 declaration 0x2c0d7d0  stock global
    float RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_DESTINATION() const;
private:
    float m_RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_ORIGIN;  // offset 0x5fc
public:
    // XP2 declaration 0x2c0d7b0  stock global
    float RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_ORIGIN() const;
private:
    int m_RELIGION_SPREAD_UNIT_CAPTURE;  // offset 0x600
public:
    // XP2 declaration 0x2b62600  stock global
    int RELIGION_SPREAD_UNIT_CAPTURE() const;
private:
    int m_RIVER_FERTILITY;  // offset 0x604
public:
    // XP2 declaration 0x2d12e70  stock global
    int RIVER_FERTILITY() const;
private:
    int m_RIVER_PLOTS_PER_EDGE;  // offset 0x608
public:
    // No separate body
    int RIVER_PLOTS_PER_EDGE() const;
private:
    int m_RIVER_SEA_WATER_RANGE_DEFAULT;  // offset 0x60c
public:
    // No separate body
    int RIVER_SEA_WATER_RANGE_DEFAULT() const;
private:
    int m_RIVER_SOURCE_MIN_RIVER_RANGE;  // offset 0x610
public:
    // No separate body
    int RIVER_SOURCE_MIN_RIVER_RANGE() const;
private:
    int m_RIVER_SOURCE_MIN_SEAWATER_RANGE;  // offset 0x614
public:
    // No separate body
    int RIVER_SOURCE_MIN_SEAWATER_RANGE() const;
private:
    int m_RIVER_SOURCE_RANGE_DEFAULT;  // offset 0x618
public:
    // No separate body
    int RIVER_SOURCE_RANGE_DEFAULT() const;
private:
    int m_ROCK_BAND_MAX_LEVEL;  // offset 0x61c
public:
    // XP2 declaration 0x2bf3cb0  stock global
    int ROCK_BAND_MAX_LEVEL() const;
private:
    int m_ROCK_BAND_MAX_PROMOTIONS;  // offset 0x620
public:
    // XP2 declaration 0x2bf3da0  stock global
    int ROCK_BAND_MAX_PROMOTIONS() const;
private:
    int m_SCIENCE_PERCENTAGE_YIELD_PER_POP;  // offset 0x624
public:
    // XP2 declaration 0x289c450  stock global
    int SCIENCE_PERCENTAGE_YIELD_PER_POP() const;
private:
    int m_SCIENCE_VICTORY_POINTS_REQUIRED;  // offset 0x628
public:
    // XP2 declaration 0x2b85660  stock global
    int SCIENCE_VICTORY_POINTS_REQUIRED() const;
private:
    int m_SHARE_WAR_GRIEVANCES_ALLY;  // offset 0x62c
public:
    // XP2 declaration 0x2ab7770  stock global
    int SHARE_WAR_GRIEVANCES_ALLY() const;
private:
    int m_SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS;  // offset 0x630
public:
    // XP2 declaration 0x2ab7780  stock global
    int SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS() const;
private:
    int m_SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT;  // offset 0x634
public:
    // XP2 declaration 0x2ab7760  stock global
    int SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT() const;
private:
    int m_SNOW_ICE_FERTILITY;  // offset 0x638
public:
    // XP2 declaration 0x2d12e80  stock global
    int SNOW_ICE_FERTILITY() const;
private:
    int m_START_DISTANCE_FERTILITY_EXCLUSION_ZONE;  // offset 0x63c
public:
    // XP2 declaration 0x2d13190  stock global
    int START_DISTANCE_FERTILITY_EXCLUSION_ZONE() const;
private:
    int m_START_DISTANCE_MAJOR_CIVILIZATION;  // offset 0x640
public:
    // XP2 declaration 0x2d130e0  stock global
    int START_DISTANCE_MAJOR_CIVILIZATION() const;
private:
    int m_START_DISTANCE_MAJOR_NATURAL_WONDER;  // offset 0x644
public:
    // No separate body
    int START_DISTANCE_MAJOR_NATURAL_WONDER() const;
private:
    int m_START_DISTANCE_MINOR_CIVILIZATION_START;  // offset 0x648
public:
    // No separate body
    int START_DISTANCE_MINOR_CIVILIZATION_START() const;
private:
    int m_START_DISTANCE_MINOR_MAJOR_CIVILIZATION;  // offset 0x64c
public:
    // No separate body
    int START_DISTANCE_MINOR_MAJOR_CIVILIZATION() const;
private:
    int m_START_DISTANCE_MINOR_NATURAL_WONDER;  // offset 0x650
public:
    // No separate body
    int START_DISTANCE_MINOR_NATURAL_WONDER() const;
private:
    int m_START_DISTANCE_RANGE_MAJOR;  // offset 0x654
public:
    // No separate body
    int START_DISTANCE_RANGE_MAJOR() const;
private:
    int m_START_DISTANCE_RANGE_MINOR;  // offset 0x658
public:
    // No separate body
    int START_DISTANCE_RANGE_MINOR() const;
private:
    int m_START_FERTILITY_WEIGHT_BONUS;  // offset 0x65c
public:
    // No separate body
    int START_FERTILITY_WEIGHT_BONUS() const;
private:
    int m_START_FERTILITY_WEIGHT_CONTINENTAL_DIVIDE;  // offset 0x660
public:
    // No separate body
    int START_FERTILITY_WEIGHT_CONTINENTAL_DIVIDE() const;
private:
    int m_START_FERTILITY_WEIGHT_LUXURY;  // offset 0x664
public:
    // No separate body
    int START_FERTILITY_WEIGHT_LUXURY() const;
private:
    int m_START_LEGENDARY_BONUS_QUANTITY;  // offset 0x668
public:
    // No separate body
    int START_LEGENDARY_BONUS_QUANTITY() const;
private:
    int m_START_LEGENDARY_LUXURY_QUANTITY;  // offset 0x66c
public:
    // No separate body
    int START_LEGENDARY_LUXURY_QUANTITY() const;
private:
    int m_STRATEGIC_RESOURCE_FERTILITY;  // offset 0x670
public:
    // XP2 declaration 0x2d12ea0  stock global
    int STRATEGIC_RESOURCE_FERTILITY() const;
private:
    int m_STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_ADDITIONAL;  // offset 0x674
public:
    // XP2 declaration 0x2d12eb0  stock global
    int STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_ADDITIONAL() const;
private:
    int m_STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_RANGE;  // offset 0x678
public:
    // XP2 declaration 0x2d12ec0  stock global
    int STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_RANGE() const;
private:
    int m_STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE;  // offset 0x67c
public:
    // XP2 declaration 0x21d5900
    int STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE() const;
private:
    int m_STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT;  // offset 0x680
public:
    // XP2 declaration 0x2bcd3d0
    int STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT() const;
private:
    int m_STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE;  // offset 0x684
public:
    // XP2 declaration 0x2bcd3e0
    int STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE() const;
private:
    int m_STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT;  // offset 0x688
public:
    // XP2 declaration 0x2bcd3f0
    int STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT() const;
private:
    int m_STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_HEALING;  // offset 0x68c
public:
    // XP2 declaration 0x2bcd410  stock global
    int STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_HEALING() const;
private:
    int m_STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING;  // offset 0x690
public:
    // XP2 declaration 0x2bcd400
    int STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING() const;
private:
    int m_TECH_COST_PERCENT_CHANGE_AFTER_GAME_ERA;  // offset 0x694
    int m_TECH_COST_PERCENT_CHANGE_BEFORE_GAME_ERA;  // offset 0x698
    int m_THRESHOLD_SHIFT_PER_ANARCHY;  // offset 0x69c
public:
    // XP2 declaration 0x278e9c0
    int THRESHOLD_SHIFT_PER_ANARCHY() const;
private:
    int m_THRESHOLD_SHIFT_PER_CITY;  // offset 0x6a0
public:
    // XP2 declaration 0x2127be0  stock global
    int THRESHOLD_SHIFT_PER_CITY() const;
private:
    int m_THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_CIVIC;  // offset 0x6a4
public:
    // XP2 declaration 0x299e410  stock global
    int THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_CIVIC() const;
private:
    int m_THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_TECH;  // offset 0x6a8
public:
    // XP2 declaration 0x299e3f0  stock global
    int THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_TECH() const;
private:
    int m_THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_CIVIC;  // offset 0x6ac
public:
    // XP2 declaration 0x299e420  stock global
    int THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_CIVIC() const;
private:
    int m_THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_TECH;  // offset 0x6b0
public:
    // XP2 declaration 0x299e400  stock global
    int THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_TECH() const;
private:
    int m_THRESHOLD_SHIFT_PER_MISSING_AMENITY;  // offset 0x6b4
public:
    // XP2 declaration 0x21d68f0  stock global
    int THRESHOLD_SHIFT_PER_MISSING_AMENITY() const;
private:
    int m_THRESHOLD_SHIFT_PER_PAST_DARK_AGE;  // offset 0x6b8
public:
    // XP2 declaration 0x278e9b0  stock global
    int THRESHOLD_SHIFT_PER_PAST_DARK_AGE() const;
private:
    int m_THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE;  // offset 0x6bc
public:
    // XP2 declaration 0x278e9a0  stock global
    int THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE() const;
private:
    bool m_TOURISM_ADVANCED_ERA_WONDER;  // offset 0x6c0
public:
    // XP2 declaration 0x2869bf0  stock global
    bool TOURISM_ADVANCED_ERA_WONDER() const;
private:
    int m_TOURISM_BASE_FROM_WONDER;  // offset 0x6c4
public:
    // XP2 declaration 0x2869be0  stock global
    int TOURISM_BASE_FROM_WONDER() const;
private:
    int m_TOURISM_BOMB_WONDER_ADDITIONAL;  // offset 0x6c8
public:
    // XP2 declaration 0x2bf3c60  stock global
    int TOURISM_BOMB_WONDER_ADDITIONAL() const;
private:
    int m_TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER;  // offset 0x6cc
public:
    // XP2 declaration 0x2a81490  stock global
    int TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER() const;
private:
    int m_TOURISM_CULTURE_PER_CITIZEN;  // offset 0x6d0
public:
    // XP2 declaration 0x2a81120  stock global
    int TOURISM_CULTURE_PER_CITIZEN() const;
private:
    int m_TOURISM_DIFFERENT_RELIGION_REDUCTION;  // offset 0x6d4
public:
    // XP2 declaration 0x2a81440  stock global
    int TOURISM_DIFFERENT_RELIGION_REDUCTION() const;
private:
    int m_TOURISM_FROM_HOLY_CITY;  // offset 0x6d8
public:
    // XP2 declaration 0x2882d60  stock global
    int TOURISM_FROM_HOLY_CITY() const;
private:
    int m_TOURISM_OPEN_BORDERS_BONUS;  // offset 0x6dc
public:
    // XP2 declaration 0x2a81480  stock global
    int TOURISM_OPEN_BORDERS_BONUS() const;
private:
    int m_TOURISM_TOURISM_TO_MOVE_CITIZEN;  // offset 0x6e0
public:
    // XP2 declaration 0x2a81550  stock global
    int TOURISM_TOURISM_TO_MOVE_CITIZEN() const;
private:
    int m_TOURISM_TRADE_ROUTE_BONUS;  // offset 0x6e4
public:
    // XP2 declaration 0x2a81470  stock global
    int TOURISM_TRADE_ROUTE_BONUS() const;
private:
    int m_TRADE_ROUTE_BASE_RANGE;  // offset 0x6e8
public:
    // XP2 declaration 0x2b985a0  stock global
    int TRADE_ROUTE_BASE_RANGE() const;
private:
    int m_TRADE_ROUTE_GOLD_CULTURAL_DOMINANCE;  // offset 0x6ec
public:
    // XP2 declaration 0x2c0d790  stock global
    int TRADE_ROUTE_GOLD_CULTURAL_DOMINANCE() const;
private:
    int m_TRADE_ROUTE_GOLD_PER_DESTINATION_DISTRICT;  // offset 0x6f0
public:
    // No separate body
    int TRADE_ROUTE_GOLD_PER_DESTINATION_DISTRICT() const;
private:
    int m_TRADE_ROUTE_GOLD_PER_ORIGIN_DISTRICT;  // offset 0x6f4
public:
    // No separate body
    int TRADE_ROUTE_GOLD_PER_ORIGIN_DISTRICT() const;
private:
    int m_TRADE_ROUTE_LAND_RANGE_REFUEL;  // offset 0x6f8
public:
    // XP2 declaration 0x2b985b0  stock global
    int TRADE_ROUTE_LAND_RANGE_REFUEL() const;
private:
    bool m_TRADE_ROUTE_PLACES_ROADS;  // offset 0x6fc
public:
    // XP2 declaration 0x2c10cf0  stock global
    bool TRADE_ROUTE_PLACES_ROADS() const;
private:
    float m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO;  // offset 0x700
public:
    // XP2 declaration 0x2c0d720  stock global
    float TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO() const;
private:
    int m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE;  // offset 0x704
public:
    // XP2 declaration 0x2c0d090  stock global
    int TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE() const;
private:
    int m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS;  // offset 0x708
public:
    // XP2 declaration 0x2c0d070  stock global
    int TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS() const;
private:
    int m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE;  // offset 0x70c
public:
    // XP2 declaration 0x2c0d080  stock global
    int TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE() const;
private:
    int m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE;  // offset 0x710
public:
    // XP2 declaration 0x2c0d0a0  stock global
    int TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE() const;
private:
    int m_TRADE_ROUTE_TURN_DURATION_BASE;  // offset 0x714
public:
    // XP2 declaration 0x2c0d510  stock global
    int TRADE_ROUTE_TURN_DURATION_BASE() const;
private:
    int m_TRADE_ROUTE_WATER_RANGE_REFUEL;  // offset 0x718
public:
    // XP2 declaration 0x2b985c0  stock global
    int TRADE_ROUTE_WATER_RANGE_REFUEL() const;
private:
    int m_TRADING_POST_GOLD_IN_FOREIGN_CITY;  // offset 0x71c
public:
    // XP2 declaration 0x2b985e0  stock global
    int TRADING_POST_GOLD_IN_FOREIGN_CITY() const;
private:
    int m_TRADING_POST_GOLD_IN_OWN_CITY;  // offset 0x720
public:
    // XP2 declaration 0x2b985f0  stock global
    int TRADING_POST_GOLD_IN_OWN_CITY() const;
private:
    int m_TUNDRA_FERTILITY_MODIFIER;  // offset 0x724
public:
    // XP2 declaration 0x2d12e90  stock global
    int TUNDRA_FERTILITY_MODIFIER() const;
private:
    float m_UNIT_ARMY_COST_MODIFIER;  // offset 0x728
public:
    // XP2 declaration 0x27b3a80  stock global
    float UNIT_ARMY_COST_MODIFIER() const;
private:
    float m_UNIT_CORPS_COST_MODIFIER;  // offset 0x72c
public:
    // XP2 declaration 0x27b3a70  stock global
    float UNIT_CORPS_COST_MODIFIER() const;
private:
    int m_UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME;  // offset 0x730
public:
    // XP2 declaration 0x2d8ce60
    int UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME() const;
private:
    int m_UNIT_MAX_DIRECT_LOYALTY_DAMAGE;  // offset 0x734
public:
    // XP2 declaration 0x243c550
    int UNIT_MAX_DIRECT_LOYALTY_DAMAGE() const;
private:
    int m_UNIT_MAX_STR_REDUCTION_INSUFFICIENT_RESOURCES;  // offset 0x738
public:
    // XP2 declaration 0x2bab2e0  stock global
    int UNIT_MAX_STR_REDUCTION_INSUFFICIENT_RESOURCES() const;
private:
    bool m_UNLOCK_EMBARKATION;  // offset 0x73c
public:
    // XP2 declaration 0x2baaa50  stock global
    bool UNLOCK_EMBARKATION() const;
private:
    int m_UPGRADE_BASE_COST;  // offset 0x740
public:
    // XP2 declaration 0x2bf5440  stock global
    int UPGRADE_BASE_COST() const;
private:
    int m_UPGRADE_MINIMUM_COST;  // offset 0x744
public:
    // XP2 declaration 0x2bf5470  stock global
    int UPGRADE_MINIMUM_COST() const;
private:
    int m_UPGRADE_MINIMUM_COST_LEVY;  // offset 0x748
public:
    // XP2 declaration 0x2bf5490  stock global
    int UPGRADE_MINIMUM_COST_LEVY() const;
private:
    int m_UPGRADE_NET_PRODUCTION_PERCENT_COST;  // offset 0x74c
public:
    // XP2 declaration 0x2bf5450  stock global
    int UPGRADE_NET_PRODUCTION_PERCENT_COST() const;
private:
    bool m_USE_OLD_WORLD_CONGRESS_FLOW;  // offset 0x750
public:
    // No separate body
    bool USE_OLD_WORLD_CONGRESS_FLOW() const;
private:
    int m_WAR_WEARINESS_DECAY_PEACE_DECLARED;  // offset 0x754
public:
    // XP2 declaration 0x208ea30  stock global
    int WAR_WEARINESS_DECAY_PEACE_DECLARED() const;
private:
    int m_WAR_WEARINESS_DECAY_TURN_AT_PEACE;  // offset 0x758
public:
    // XP2 declaration 0x2ab7ae0  stock global
    int WAR_WEARINESS_DECAY_TURN_AT_PEACE() const;
private:
    int m_WAR_WEARINESS_DECAY_TURN_AT_WAR;  // offset 0x75c
public:
    // XP2 declaration 0x2ab7ad0  stock global
    int WAR_WEARINESS_DECAY_TURN_AT_WAR() const;
private:
    int m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_AT_WAR_CITY;  // offset 0x760
public:
    // XP2 declaration 0x2ab7b50  stock global
    int WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_AT_WAR_CITY() const;
private:
    int m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_FOUNDED_CITY;  // offset 0x764
public:
    // XP2 declaration 0x2ab7bf0  stock global
    int WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_FOUNDED_CITY() const;
private:
    int m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY;  // offset 0x768
public:
    // XP2 declaration 0x2ab7bb0  stock global
    int WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY() const;
private:
    int m_WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS;  // offset 0x76c
public:
    // XP2 declaration 0x28e1230  stock global
    int WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS() const;
private:
    int m_WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS;  // offset 0x770
public:
    // XP2 declaration 0x28e1240  stock global
    int WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS() const;
private:
    int m_WAR_WEARINESS_PER_UNIT_KILLED;  // offset 0x774
public:
    // XP2 declaration 0x28e1250  stock global
    int WAR_WEARINESS_PER_UNIT_KILLED() const;
private:
    int m_WAR_WEARINESS_PER_WMD_LAUNCHED;  // offset 0x778
public:
    // XP2 declaration 0x28e1260
    int WAR_WEARINESS_PER_WMD_LAUNCHED() const;
private:
    int m_WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS;  // offset 0x77c
public:
    // XP2 declaration 0x208ea20  stock global
    int WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS() const;
private:
    int m_WAR_WEARINESS_WARMONGER_BASE;  // offset 0x780
public:
    // XP2 declaration 0x28e1280  stock global
    int WAR_WEARINESS_WARMONGER_BASE() const;
private:
    int m_WARMONGER_CITY_PERCENT_OF_DOW;  // offset 0x784
public:
    // XP2 declaration 0x2ab7470  stock global
    int WARMONGER_CITY_PERCENT_OF_DOW() const;
private:
    int m_WARMONGER_FINAL_MAJOR_CITY_MULTIPLIER;  // offset 0x788
public:
    // XP2 declaration 0x2ab7850  stock global
    int WARMONGER_FINAL_MAJOR_CITY_MULTIPLIER() const;
private:
    int m_WARMONGER_FINAL_MINOR_CITY_MULTIPLIER;  // offset 0x78c
public:
    // No separate body
    int WARMONGER_FINAL_MINOR_CITY_MULTIPLIER() const;
private:
    int m_WARMONGER_LIBERATE_POINTS;  // offset 0x790
public:
    // XP2 declaration 0x2ab7810  stock global
    int WARMONGER_LIBERATE_POINTS() const;
private:
    int m_WARMONGER_RAZE_PENALTY_PERCENT;  // offset 0x794
public:
    // XP2 declaration 0x2ab7440  stock global
    int WARMONGER_RAZE_PENALTY_PERCENT() const;
private:
    int m_WARMONGER_REDUCTION_IF_AT_WAR;  // offset 0x798
public:
    // XP2 declaration 0x2ab8ac0  stock global
    int WARMONGER_REDUCTION_IF_AT_WAR() const;
private:
    int m_WARMONGER_REDUCTION_IF_DENOUNCED;  // offset 0x79c
public:
    // XP2 declaration 0x2ab8ab0  stock global
    int WARMONGER_REDUCTION_IF_DENOUNCED() const;
private:
    int m_WARMONGER_STOP_OCCUPYING_REFUND_PERCENT;  // offset 0x7a0
public:
    // XP2 declaration 0x2ab7880  stock global
    int WARMONGER_STOP_OCCUPYING_REFUND_PERCENT() const;
private:
    int m_WONDER_FREE_TILES_UPON_COMPLETION;  // offset 0x7a4
public:
    // XP2 declaration 0x2860250  stock global
    int WONDER_FREE_TILES_UPON_COMPLETION() const;
private:
    int m_WORLD_CONGRESS_ALLIANCE_FAVOR_PER_TURN;  // offset 0x7a8
public:
    // XP2 declaration 0x2ab88c0  stock global
    int WORLD_CONGRESS_ALLIANCE_FAVOR_PER_TURN() const;
private:
    int m_WORLD_CONGRESS_BASELINE_FAVOR_PER_TURN;  // offset 0x7ac
public:
    // XP2 declaration 0x2a67790  stock global
    int WORLD_CONGRESS_BASELINE_FAVOR_PER_TURN() const;
private:
    int m_WORLD_CONGRESS_INITIAL_ERA;  // offset 0x7b0
public:
    // XP2 declaration 0x2c4eff0  stock global
    int WORLD_CONGRESS_INITIAL_ERA() const;
private:
    float m_WORLD_CONGRESS_MAJORITY_LEADER_MINIMUM;  // offset 0x7b4
public:
    // No separate body
    float WORLD_CONGRESS_MAJORITY_LEADER_MINIMUM() const;
private:
    int m_WORLD_CONGRESS_MAX_TIME_BETWEEN_MEETINGS;  // offset 0x7b8
public:
    // XP2 declaration 0x2be2b40  stock global
    int WORLD_CONGRESS_MAX_TIME_BETWEEN_MEETINGS() const;
private:
    int m_WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS;  // offset 0x7bc
public:
    // XP2 declaration 0x2be2b50  stock global
    int WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS() const;
private:
    float m_WORLD_CONGRESS_NEARLY_TIED_RANGE;  // offset 0x7c0
public:
    // No separate body
    float WORLD_CONGRESS_NEARLY_TIED_RANGE() const;
private:
    int m_WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN;  // offset 0x7c4
public:
    // XP2 declaration 0x2939170  stock global
    int WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN() const;
private:
    int m_WORLD_CONGRESS_REQUEST_FOR_MILITARY_AID_GRIEVANCES_MIN;  // offset 0x7c8
public:
    // XP2 declaration 0x2939180  stock global
    int WORLD_CONGRESS_REQUEST_FOR_MILITARY_AID_GRIEVANCES_MIN() const;
private:
    int m_WORLD_CONGRESS_SUZERAIN_FAVOR_PER_TURN;  // offset 0x7cc
public:
    // XP2 declaration 0x2c4f040  stock global
    int WORLD_CONGRESS_SUZERAIN_FAVOR_PER_TURN() const;
private:
    int m_WORLD_CONGRESS_TRADE_PARTNER_FAVOR_PER_TURN;  // offset 0x7d0
public:
    // XP2 declaration 0x2b985d0  stock global
    int WORLD_CONGRESS_TRADE_PARTNER_FAVOR_PER_TURN() const;
private:
    int m_YIELD_FOOD_CITY_TERRAIN_REPLACE;  // offset 0x7d4
public:
    // XP2 declaration 0x2bf6a70  stock global
    int YIELD_FOOD_CITY_TERRAIN_REPLACE() const;
private:
    int m_YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM;  // offset 0x7d8
public:
    // XP2 declaration 0x2b14710  stock global
    int YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM() const;
private:
    int m_YIELD_PRODUCTION_CITY_TERRAIN_REPLACE;  // offset 0x7dc
public:
    // XP2 declaration 0x2bf6a80  stock global
    int YIELD_PRODUCTION_CITY_TERRAIN_REPLACE() const;
private:
    // XP2 declaration 0x29b0e20
    float GetFloat(Database::IDatabaseQuery1 * pQuery, const char * szName) const;
    // XP2 declaration 0x29b0ed0
    int GetInt(Database::IDatabaseQuery1 * pQuery, const char * szName) const;
    // XP2 declaration 0x29b0e80
    bool GetBool(Database::IDatabaseQuery1 * pQuery, const char * szName) const;
    // XP2 declaration 0x29b0ca0  stock global
    bool Get(Database::IDatabaseQuery1 * pQuery, const char * szName, float * pkValue, float fDefault) const;
    // XP2 declaration 0x29b0f20
    bool Get(Database::IDatabaseQuery1 * pQuery, const char * szName, GameCore::FixedPoint * pkValue, GameCore::FixedPoint xDefault) const;
    // XP2 declaration 0x29b0c20  stock global
    bool Get(Database::IDatabaseQuery1 * pQuery, const char * szName, int * pkValue, int iDefault) const;
    // XP2 declaration 0x29b0da0  stock global
    bool Get(Database::IDatabaseQuery1 * pQuery, const char * szName, uint * pkValue, uint uiDefault) const;
    // XP2 declaration 0x29b0d20  stock global
    bool Get(Database::IDatabaseQuery1 * pQuery, const char * szName, bool * pkValue, bool bDefault) const;
};
}
#endif // XP2 scaffold

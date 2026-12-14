#pragma once

#include "XP2/Types.hpp"
#include "Database/Interfaces.hpp"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>

struct sqlite3;
struct sqlite3_stmt;

namespace GameCore::Game { class GlobalParameters; }

namespace Simulation::Rules {

// Local adapter for immutable gameplay.sqlite exports. Only use constant,
// application-owned queries. Keep the catalog alive until its queries finish.
class Catalog {
public:
    explicit Catalog(const std::filesystem::path& file);
    ~Catalog();
    // The catalog owns the SQLite handle for the lifetime of all prepared queries.
    std::unique_ptr<Database::IDatabaseConnection1> connection() const;
    Catalog(const Catalog&) = delete;
    Catalog& operator=(const Catalog&) = delete;
private:
    friend class Query;
    sqlite3* db_ = nullptr;
};

class Query final : public Database::IDatabaseQuery1 {
public:
    Query(const Catalog&, const char* sql);
    ~Query();
    Query(const Query&) = delete;
    Query& operator=(const Query&) = delete;
    bool Next();

    // Immutable export reads enforce the declared value domains.
    void Destroy() override;
    bool Step() override { return Next(); }
    bool Reset() override;
    bool Bind(int parameter, const char* value, bool copy) override;
    bool Bind(int parameter, int value) override;
    int ColumnType(int column) override;
    const char* GetText(int column) override;
    bool GetBool(int column) override { return Boolean(column); }
    int GetInt(int column) override { return Integer(column); }
    float GetFloat(int column) override;

    [[nodiscard]] bool IsNull(int column) const;
    [[nodiscard]] std::int32_t Integer(int column) const;
    [[nodiscard]] bool Boolean(int column) const;
    [[nodiscard]] std::string Text(int column) const;
private:
    const char* CheckedText(int column) const;
    sqlite3* db_;
    sqlite3_stmt* statement_ = nullptr;
    friend class ::GameCore::Game::GlobalParameters;
    bool done_ = false;
};

} // namespace Simulation::Rules

namespace GameCore::Game {
class GlobalParameters {
public:
    explicit GlobalParameters(const Simulation::Rules::Catalog* db = nullptr);
    void Initialize(const Simulation::Rules::Catalog* db);
    bool Get(Simulation::Rules::Query*, const char* name, std::uint32_t* out, std::uint32_t fallback) const;
    bool Get(Simulation::Rules::Query*, const char* name, std::int32_t* out, std::int32_t fallback) const;
    bool Get(Simulation::Rules::Query*, const char* name, float* out, float fallback) const;
    bool Get(Simulation::Rules::Query*, const char* name, bool* out, bool fallback) const;

    // Linux XP2 RVA 0x2b34c90
    [[nodiscard]] std::int32_t AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS() const { return m_AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS; }
    // Linux XP2 RVA 0x2b34c80
    [[nodiscard]] std::int32_t AGENDAS_MAJOR_CIV_RANDOM_AGENDAS() const { return m_AGENDAS_MAJOR_CIV_RANDOM_AGENDAS; }
    // Linux XP2 RVA 0x2747490
    [[nodiscard]] std::int32_t ALLIANCE_LEVEL_COUNT() const { return m_ALLIANCE_LEVEL_COUNT; }
    // Linux XP2 RVA 0x27cf1c0
    [[nodiscard]] std::int32_t ALLIANCE_LEVEL_THREE_XP() const { return m_ALLIANCE_LEVEL_THREE_XP; }
    // Linux XP2 RVA 0x27cf1b0
    [[nodiscard]] std::int32_t ALLIANCE_LEVEL_TWO_XP() const { return m_ALLIANCE_LEVEL_TWO_XP; }
    // Linux XP2 RVA 0x29887b0
    [[nodiscard]] std::int32_t ALLIANCE_POINTS_FOR_SOCIETY() const { return m_ALLIANCE_POINTS_FOR_SOCIETY; }
    // Linux XP2 RVA 0x2988780
    [[nodiscard]] std::int32_t ALLIANCE_POINTS_FOR_TRADE() const { return m_ALLIANCE_POINTS_FOR_TRADE; }
    // Linux XP2 RVA 0x2988770
    [[nodiscard]] std::int32_t ALLIANCE_POINTS_MULTIPLIER() const { return m_ALLIANCE_POINTS_MULTIPLIER; }
    // Linux XP2 RVA 0x29613f0
    [[nodiscard]] std::int32_t ARCHAEOLOGY_MAX_ERA() const { return m_ARCHAEOLOGY_MAX_ERA; }
    // Linux XP2 RVA 0x2961020
    [[nodiscard]] std::int32_t ARCHAEOLOGY_SITES_PER_CIV_LAND() const { return m_ARCHAEOLOGY_SITES_PER_CIV_LAND; }
    // Linux XP2 RVA 0x2961030
    [[nodiscard]] std::int32_t ARCHAEOLOGY_SITES_PER_CIV_SEA() const { return m_ARCHAEOLOGY_SITES_PER_CIV_SEA; }
    // Linux XP2 RVA 0x2d19cd0
    [[nodiscard]] float AVOID_FEATURE_MAX_MULTIPLIER() const { return m_AVOID_FEATURE_MAX_MULTIPLIER; }
    // Linux XP2 RVA 0x2d19ce0
    [[nodiscard]] std::int32_t AVOID_FEATURE_MAX_THRESHOLD() const { return m_AVOID_FEATURE_MAX_THRESHOLD; }
    // Linux XP2 RVA 0x28297a0
    [[nodiscard]] std::int32_t BARBARIAN_BOLDNESS_PER_KILL() const { return m_BARBARIAN_BOLDNESS_PER_KILL; }
    // Linux XP2 RVA 0x28297b0
    [[nodiscard]] std::int32_t BARBARIAN_BOLDNESS_PER_SCOUT_LOST() const { return m_BARBARIAN_BOLDNESS_PER_SCOUT_LOST; }
    // Linux XP2 RVA 0x2829570
    [[nodiscard]] std::int32_t BARBARIAN_BOLDNESS_PER_TURN() const { return m_BARBARIAN_BOLDNESS_PER_TURN; }
    // Linux XP2 RVA 0x28297c0
    [[nodiscard]] std::int32_t BARBARIAN_BOLDNESS_PER_UNIT_LOST() const { return m_BARBARIAN_BOLDNESS_PER_UNIT_LOST; }
    // Linux XP2 RVA 0x2832f60
    [[nodiscard]] std::int32_t BARBARIAN_CAMP_EXTRA_DISTANCE_PER_LOW_DIFFICULTY() const { return m_BARBARIAN_CAMP_EXTRA_DISTANCE_PER_LOW_DIFFICULTY; }
    // Linux XP2 RVA 0x2832d90
    [[nodiscard]] std::int32_t BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD() const { return m_BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD; }
    // Linux XP2 RVA 0x28325b0
    [[nodiscard]] std::int32_t BARBARIAN_CAMP_MAX_PER_MAJOR_CIV() const { return m_BARBARIAN_CAMP_MAX_PER_MAJOR_CIV; }
    // Linux XP2 RVA 0x2832f30
    [[nodiscard]] std::int32_t BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP() const { return m_BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP; }
    // Linux XP2 RVA 0x2832f50
    [[nodiscard]] std::int32_t BARBARIAN_CAMP_MINIMUM_DISTANCE_CITY() const { return m_BARBARIAN_CAMP_MINIMUM_DISTANCE_CITY; }
    // Linux XP2 RVA 0x263db50
    [[nodiscard]] std::int32_t BARBARIAN_CLANS_BRIBE_COST_PER_CITY() const { return m_BARBARIAN_CLANS_BRIBE_COST_PER_CITY; }
    // Linux XP2 RVA 0x2829490
    [[nodiscard]] std::int32_t BARBARIAN_CLANS_CIV_CONVERSION_INCREMENT_CHANCE() const { return m_BARBARIAN_CLANS_CIV_CONVERSION_INCREMENT_CHANCE; }
    // Linux XP2 RVA 0x263cda0
    [[nodiscard]] std::int32_t BARBARIAN_CLANS_CIV_CONVERSION_POINTS_STANDARD() const { return m_BARBARIAN_CLANS_CIV_CONVERSION_POINTS_STANDARD; }
    // Linux XP2 RVA 0x263db40
    [[nodiscard]] float BARBARIAN_CLANS_HIRE_COST_SCALAR() const { return m_BARBARIAN_CLANS_HIRE_COST_SCALAR; }
    // Linux XP2 RVA 0x263db60
    [[nodiscard]] float BARBARIAN_CLANS_RANSOM_COST_SCALAR() const { return m_BARBARIAN_CLANS_RANSOM_COST_SCALAR; }
    // Linux XP2 RVA 0x28294a0
    [[nodiscard]] std::int32_t BARBARIAN_CLANS_TECH_STEAL_INTERVAL_STANDARD() const { return m_BARBARIAN_CLANS_TECH_STEAL_INTERVAL_STANDARD; }
    // Linux XP2 RVA 0x28294b0
    [[nodiscard]] std::int32_t BARBARIAN_CLANS_TECH_STEAL_VARIANCE_STANDARD() const { return m_BARBARIAN_CLANS_TECH_STEAL_VARIANCE_STANDARD; }
    // Linux XP2 RVA 0x263cf20
    [[nodiscard]] std::int32_t BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD() const { return m_BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD; }
    // Linux XP2 RVA 0x263d4b0
    [[nodiscard]] std::int32_t BARBARIAN_CLANS_UNIQUE_UNIT_STRENGTH_RANGE() const { return m_BARBARIAN_CLANS_UNIQUE_UNIT_STRENGTH_RANGE; }
    // Linux XP2 RVA 0x21acb50
    [[nodiscard]] std::int32_t BARBARIAN_DEFENSE_ALL_UNITS() const { return m_BARBARIAN_DEFENSE_ALL_UNITS; }
    // Linux XP2 RVA 0x21acb60
    [[nodiscard]] std::int32_t BARBARIAN_DEFENSE_RANGED_UNITS() const { return m_BARBARIAN_DEFENSE_RANGED_UNITS; }
    // Linux XP2 RVA 0x2832cb0
    [[nodiscard]] std::int32_t BARBARIAN_LOWER_THROTTLE_PER_DIFFICULTY() const { return m_BARBARIAN_LOWER_THROTTLE_PER_DIFFICULTY; }
    // Linux XP2 RVA 0x2832ca0
    [[nodiscard]] std::int32_t BARBARIAN_MAX_THROTTLE_PER_RAID() const { return m_BARBARIAN_MAX_THROTTLE_PER_RAID; }
    // Linux XP2 RVA 0x2832d20
    [[nodiscard]] std::int32_t BARBARIAN_TECH_PERCENT() const { return m_BARBARIAN_TECH_PERCENT; }
    // Linux XP2 RVA 0x2d12e10
    [[nodiscard]] std::int32_t BONUS_RESOURCE_FERTILITY() const { return m_BONUS_RESOURCE_FERTILITY; }
    // Linux XP2 RVA 0x28790e0
    [[nodiscard]] std::int32_t CAPITAL_IDENTITY_PRESSURE_MAXIMUM() const { return m_CAPITAL_IDENTITY_PRESSURE_MAXIMUM; }
    // Linux XP2 RVA 0x28790f0
    [[nodiscard]] std::int32_t CAPITAL_IDENTITY_PRESSURE_MINIMUM() const { return m_CAPITAL_IDENTITY_PRESSURE_MINIMUM; }
    // Linux XP2 RVA 0x2a6c650
    [[nodiscard]] std::int32_t CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MAXIUMUM_BASE() const { return m_CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MAXIUMUM_BASE; }
    // Linux XP2 RVA 0x28790d0
    [[nodiscard]] std::int32_t CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MINIMUM() const { return m_CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MINIMUM; }
    // Linux XP2 RVA 0x2879970
    [[nodiscard]] std::int32_t CITIZEN_IDENTITY_GREAT_WORK_RADIUS_CUTOFF() const { return m_CITIZEN_IDENTITY_GREAT_WORK_RADIUS_CUTOFF; }
    // Linux XP2 RVA 0x287ece0
    [[nodiscard]] std::int32_t CITIZEN_IDENTITY_PRESSURE_BASE() const { return m_CITIZEN_IDENTITY_PRESSURE_BASE; }
    // Linux XP2 RVA 0x2878ff0
    [[nodiscard]] std::int32_t CITIZEN_IDENTITY_PRESSURE_CAPITAL() const { return m_CITIZEN_IDENTITY_PRESSURE_CAPITAL; }
    // Linux XP2 RVA 0x28791a0
    [[nodiscard]] std::int32_t CITIZEN_IDENTITY_PRESSURE_MOD_CULTURAL_DOMINANCE() const { return m_CITIZEN_IDENTITY_PRESSURE_MOD_CULTURAL_DOMINANCE; }
    // Linux XP2 RVA 0x2878f70
    [[nodiscard]] std::int32_t CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF() const { return m_CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF; }
    // Linux XP2 RVA 0x2879e60
    [[nodiscard]] std::int32_t CITIZEN_IDENTITY_WONDER_RADIUS_CUTOFF() const { return m_CITIZEN_IDENTITY_WONDER_RADIUS_CUTOFF; }
    // Linux XP2 RVA 0x2be5810
    [[nodiscard]] std::int32_t CITY_AMENITIES_FOR_FREE() const { return m_CITY_AMENITIES_FOR_FREE; }
    // Linux XP2 RVA 0x28bcf10
    [[nodiscard]] std::int32_t CITY_CAPTURED_DAMAGE_PERCENTAGE() const { return m_CITY_CAPTURED_DAMAGE_PERCENTAGE; }
    // Linux XP2 RVA 0x285fa60
    [[nodiscard]] bool CITY_CENTER_TRAIN_WHEN_CONTAMINATED() const { return m_CITY_CENTER_TRAIN_WHEN_CONTAMINATED; }
    // Linux XP2 RVA 0x2be5850
    [[nodiscard]] std::int32_t CITY_FOOD_CONSUMPTION_PER_POPULATION() const { return m_CITY_FOOD_CONSUMPTION_PER_POPULATION; }
    // Linux XP2 RVA 0x2be5840
    [[nodiscard]] float CITY_GROWTH_EXPONENT() const { return m_CITY_GROWTH_EXPONENT; }
    // Linux XP2 RVA 0x2be5830
    [[nodiscard]] std::int32_t CITY_GROWTH_MULTIPLIER() const { return m_CITY_GROWTH_MULTIPLIER; }
    // Linux XP2 RVA 0x288c5c0
    [[nodiscard]] float CITY_GROWTH_OCCUPATION_MULTIPLIER() const { return m_CITY_GROWTH_OCCUPATION_MULTIPLIER; }
    // Linux XP2 RVA 0x2be5820
    [[nodiscard]] std::int32_t CITY_GROWTH_THRESHOLD() const { return m_CITY_GROWTH_THRESHOLD; }
    // Linux XP2 RVA 0x2be5870
    [[nodiscard]] std::int32_t CITY_HOUSING_LEFT_25PCT_GROWTH() const { return m_CITY_HOUSING_LEFT_25PCT_GROWTH; }
    // Linux XP2 RVA 0x2be5880
    [[nodiscard]] std::int32_t CITY_HOUSING_LEFT_50PCT_GROWTH() const { return m_CITY_HOUSING_LEFT_50PCT_GROWTH; }
    // Linux XP2 RVA 0x2be5860
    [[nodiscard]] std::int32_t CITY_HOUSING_LEFT_ZERO_GROWTH() const { return m_CITY_HOUSING_LEFT_ZERO_GROWTH; }
    // Linux XP2 RVA 0x2889790
    [[nodiscard]] std::int32_t CITY_MAX_BUY_PLOT_RANGE() const { return m_CITY_MAX_BUY_PLOT_RANGE; }
    // Linux XP2 RVA 0x206dfb0
    [[nodiscard]] std::int32_t CITY_MIN_DISTANCE_FOR_INCURSION() const { return m_CITY_MIN_DISTANCE_FOR_INCURSION; }
    // Linux XP2 RVA 0x212a130
    [[nodiscard]] std::int32_t CITY_MIN_RANGE() const { return m_CITY_MIN_RANGE; }
    // Linux XP2 RVA 0x2bcad50
    [[nodiscard]] std::int32_t CITY_MOVEMENT_COST() const { return m_CITY_MOVEMENT_COST; }
    // Linux XP2 RVA 0x2871090
    [[nodiscard]] std::int32_t CITY_NORMAL_PLOT_WORKER_CAPACITY() const { return m_CITY_NORMAL_PLOT_WORKER_CAPACITY; }
    // Linux XP2 RVA 0x2be5800
    [[nodiscard]] std::int32_t CITY_POP_PER_AMENITY() const { return m_CITY_POP_PER_AMENITY; }
    // Linux XP2 RVA 0x21d5980
    [[nodiscard]] std::int32_t CITY_POPULATION_AQUEDUCT_BOOST() const { return m_CITY_POPULATION_AQUEDUCT_BOOST; }
    // Linux XP2 RVA 0x288c6b0
    [[nodiscard]] std::int32_t CITY_POPULATION_AQUEDUCT_MIN() const { return m_CITY_POPULATION_AQUEDUCT_MIN; }
    // Linux XP2 RVA 0x288c6a0
    [[nodiscard]] std::int32_t CITY_POPULATION_COAST() const { return m_CITY_POPULATION_COAST; }
    // Linux XP2 RVA 0x2a5cd20
    [[nodiscard]] float CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE() const { return m_CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE; }
    // Linux XP2 RVA 0x288c660
    [[nodiscard]] std::int32_t CITY_POPULATION_NO_WATER() const { return m_CITY_POPULATION_NO_WATER; }
    // Linux XP2 RVA 0x288c690
    [[nodiscard]] std::int32_t CITY_POPULATION_RIVER_LAKE() const { return m_CITY_POPULATION_RIVER_LAKE; }
    // Linux XP2 RVA 0x297a960
    [[nodiscard]] std::int32_t CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA() const { return m_CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA; }
    // Linux XP2 RVA 0x297a970
    [[nodiscard]] std::int32_t CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA() const { return m_CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA; }
    // Linux XP2 RVA 0x29744b0
    [[nodiscard]] std::int32_t CLIMATE_CO2_PERCENT_FROM_UNITS() const { return m_CLIMATE_CO2_PERCENT_FROM_UNITS; }
    // Linux XP2 RVA 0x2d12e20
    [[nodiscard]] std::int32_t COAST_FERTILITY() const { return m_COAST_FERTILITY; }
    // Linux XP2 RVA 0x2be2570
    [[nodiscard]] std::int32_t COASTAL_RAID_ADVANCED_MOVEMENT_COST() const { return m_COASTAL_RAID_ADVANCED_MOVEMENT_COST; }
    // Linux XP2 RVA 0x2be2380
    [[nodiscard]] std::int32_t COMBAT_AIR_SUPPORT_BONUS_MODIFIER() const { return m_COMBAT_AIR_SUPPORT_BONUS_MODIFIER; }
    // Linux XP2 RVA 0x2be23c0
    [[nodiscard]] std::int32_t COMBAT_AMPHIBIOUS_ATTACK_PENALTY() const { return m_COMBAT_AMPHIBIOUS_ATTACK_PENALTY; }
    // Linux XP2 RVA 0x2be2390
    [[nodiscard]] std::int32_t COMBAT_ANTI_AIR_SUPPORT_BONUS_MODIFIER() const { return m_COMBAT_ANTI_AIR_SUPPORT_BONUS_MODIFIER; }
    // Linux XP2 RVA 0x2c2c510
    [[nodiscard]] std::int32_t COMBAT_ARMY_ANTIAIR_STRENGTH_MODIFIER() const { return m_COMBAT_ARMY_ANTIAIR_STRENGTH_MODIFIER; }
    // Linux XP2 RVA 0x2004510
    [[nodiscard]] std::int32_t COMBAT_ARMY_STRENGTH_MODIFIER() const { return m_COMBAT_ARMY_STRENGTH_MODIFIER; }
    // Linux XP2 RVA 0x2be24b0
    [[nodiscard]] std::int32_t COMBAT_BASE_CAPTURE_STRENGTH_DIFFERENCE() const { return m_COMBAT_BASE_CAPTURE_STRENGTH_DIFFERENCE; }
    // Linux XP2 RVA 0x2be2130
    [[nodiscard]] std::int32_t COMBAT_BASE_DAMAGE() const { return m_COMBAT_BASE_DAMAGE; }
    // Linux XP2 RVA 0x213ce20
    [[nodiscard]] std::int32_t COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER() const { return m_COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER; }
    // Linux XP2 RVA 0x281a3c0
    [[nodiscard]] bool COMBAT_CITIES_OCCUPIED_FOREVER() const { return m_COMBAT_CITIES_OCCUPIED_FOREVER; }
    // Linux XP2 RVA 0x2c2c500
    [[nodiscard]] std::int32_t COMBAT_CORPS_ANTIAIR_STRENGTH_MODIFIER() const { return m_COMBAT_CORPS_ANTIAIR_STRENGTH_MODIFIER; }
    // Linux XP2 RVA 0x2004500
    [[nodiscard]] std::int32_t COMBAT_CORPS_STRENGTH_MODIFIER() const { return m_COMBAT_CORPS_STRENGTH_MODIFIER; }
    // Linux XP2 RVA 0x2be2190
    [[nodiscard]] std::int32_t COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD() const { return m_COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD; }
    // Linux XP2 RVA 0x2be21a0
    [[nodiscard]] std::int32_t COMBAT_DEFENSE_DAMAGE_PERCENT_MELEE() const { return m_COMBAT_DEFENSE_DAMAGE_PERCENT_MELEE; }
    // Linux XP2 RVA 0x2be21b0
    [[nodiscard]] std::int32_t COMBAT_DEFENSE_DAMAGE_PERCENT_RANGED() const { return m_COMBAT_DEFENSE_DAMAGE_PERCENT_RANGED; }
    // Linux XP2 RVA 0x2be2340
    [[nodiscard]] std::int32_t COMBAT_FLANKING_BONUS_MODIFIER() const { return m_COMBAT_FLANKING_BONUS_MODIFIER; }
    // Linux XP2 RVA 0x2921a60
    [[nodiscard]] std::int32_t COMBAT_GARRISON_MILITIA_MODIFIER() const { return m_COMBAT_GARRISON_MILITIA_MODIFIER; }
    // Linux XP2 RVA 0x2167850
    [[nodiscard]] std::int32_t COMBAT_HEAL_CITY_GARRISON() const { return m_COMBAT_HEAL_CITY_GARRISON; }
    // Linux XP2 RVA 0x285f850
    [[nodiscard]] std::int32_t COMBAT_HEAL_CITY_OUTER_DEFENSES() const { return m_COMBAT_HEAL_CITY_OUTER_DEFENSES; }
    // Linux XP2 RVA 0x2bf5690
    [[nodiscard]] std::int32_t COMBAT_HEAL_LAND_ENEMY() const { return m_COMBAT_HEAL_LAND_ENEMY; }
    // Linux XP2 RVA 0x2bf5680
    [[nodiscard]] std::int32_t COMBAT_HEAL_LAND_FRIENDLY() const { return m_COMBAT_HEAL_LAND_FRIENDLY; }
    // Linux XP2 RVA 0x2bf56a0
    [[nodiscard]] std::int32_t COMBAT_HEAL_LAND_NEUTRAL() const { return m_COMBAT_HEAL_LAND_NEUTRAL; }
    // Linux XP2 RVA 0x2bf55e0
    [[nodiscard]] std::int32_t COMBAT_HEAL_NAVAL_ENEMY() const { return m_COMBAT_HEAL_NAVAL_ENEMY; }
    // Linux XP2 RVA 0x2bf55c0
    [[nodiscard]] std::int32_t COMBAT_HEAL_NAVAL_FRIENDLY() const { return m_COMBAT_HEAL_NAVAL_FRIENDLY; }
    // Linux XP2 RVA 0x2bf5600
    [[nodiscard]] std::int32_t COMBAT_HEAL_NAVAL_NEUTRAL() const { return m_COMBAT_HEAL_NAVAL_NEUTRAL; }
    // Linux XP2 RVA 0x285fc70
    [[nodiscard]] std::int32_t COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN() const { return m_COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN; }
    // Linux XP2 RVA 0x2da8aa0
    [[nodiscard]] std::int32_t COMBAT_HEAL_RELIGIOUS_CHARGE() const { return m_COMBAT_HEAL_RELIGIOUS_CHARGE; }
    // Linux XP2 RVA 0x28e1170
    [[nodiscard]] bool COMBAT_KEEP_ALL_CITIES_ON_CAPTURE() const { return m_COMBAT_KEEP_ALL_CITIES_ON_CAPTURE; }
    // Linux XP2 RVA 0x2be20d0
    [[nodiscard]] std::int32_t COMBAT_MAX_EXTRA_DAMAGE() const { return m_COMBAT_MAX_EXTRA_DAMAGE; }
    // Linux XP2 RVA 0x21c1170
    [[nodiscard]] std::int32_t COMBAT_MAX_HIT_POINTS() const { return m_COMBAT_MAX_HIT_POINTS; }
    // Linux XP2 RVA 0x2c2c480
    [[nodiscard]] std::int32_t COMBAT_MAX_NUM_ATTACKS() const { return m_COMBAT_MAX_NUM_ATTACKS; }
    // Linux XP2 RVA 0x2be2150
    [[nodiscard]] std::int32_t COMBAT_MIN_CIVILIAN_DAMAGE_PERCENT() const { return m_COMBAT_MIN_CIVILIAN_DAMAGE_PERCENT; }
    // Linux XP2 RVA 0x2be2490
    [[nodiscard]] std::int32_t COMBAT_MIN_HEALTH_PERCENT_TO_ADVANCED_AIR_PILLAGE() const { return m_COMBAT_MIN_HEALTH_PERCENT_TO_ADVANCED_AIR_PILLAGE; }
    // Linux XP2 RVA 0x2be24a0
    [[nodiscard]] std::int32_t COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE() const { return m_COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE; }
    // Linux XP2 RVA 0x2b85400
    [[nodiscard]] std::int32_t COMBAT_MINIMUM_CITY_STRIKE_STRENGTH() const { return m_COMBAT_MINIMUM_CITY_STRIKE_STRENGTH; }
    // Linux XP2 RVA 0x2be2120
    [[nodiscard]] std::int32_t COMBAT_MINIMUM_DAMAGE() const { return m_COMBAT_MINIMUM_DAMAGE; }
    // Linux XP2 RVA 0x2be23b0
    [[nodiscard]] std::int32_t COMBAT_POPULATION_PER_STRENGTH() const { return m_COMBAT_POPULATION_PER_STRENGTH; }
    // Linux XP2 RVA 0x2be2140
    [[nodiscard]] std::int32_t COMBAT_POWER_DAMPENER() const { return m_COMBAT_POWER_DAMPENER; }
    // Linux XP2 RVA 0x20dec00
    [[nodiscard]] float COMBAT_POWER_SCALING() const { return m_COMBAT_POWER_SCALING; }
    // Linux XP2 RVA 0x28e1310
    [[nodiscard]] std::int32_t COMBAT_PUSHBACK_STRENGTH_MODIFIER() const { return m_COMBAT_PUSHBACK_STRENGTH_MODIFIER; }
    // Linux XP2 RVA 0x2be2450
    [[nodiscard]] std::int32_t COMBAT_RANGED_VS_DISTRICT_STRENGTH_MODIFIER() const { return m_COMBAT_RANGED_VS_DISTRICT_STRENGTH_MODIFIER; }
    // Linux XP2 RVA 0x2bf1e90
    [[nodiscard]] bool COMBAT_RAZE_ANY_CITY() const { return m_COMBAT_RAZE_ANY_CITY; }
    // Linux XP2 RVA 0x2be2300
    [[nodiscard]] std::int32_t COMBAT_RELIGIOUS_FOLLOWING_CITY_TILE() const { return m_COMBAT_RELIGIOUS_FOLLOWING_CITY_TILE; }
    // Linux XP2 RVA 0x2be2310
    [[nodiscard]] std::int32_t COMBAT_RELIGIOUS_HOLY_CITY_TILE() const { return m_COMBAT_RELIGIOUS_HOLY_CITY_TILE; }
    // Linux XP2 RVA 0x2be22f0
    [[nodiscard]] std::int32_t COMBAT_RIVER_DEFENSE() const { return m_COMBAT_RIVER_DEFENSE; }
    // Linux XP2 RVA 0x2921a90
    [[nodiscard]] float COMBAT_STRENGTH_FROM_ENVOYS() const { return m_COMBAT_STRENGTH_FROM_ENVOYS; }
    // Linux XP2 RVA 0x2be2360
    [[nodiscard]] std::int32_t COMBAT_SUPPORT_BONUS_MODIFIER() const { return m_COMBAT_SUPPORT_BONUS_MODIFIER; }
    // Linux XP2 RVA 0x20044f0
    [[nodiscard]] std::int32_t COMBAT_WOUNDED_DAMAGE_MULTIPLIER() const { return m_COMBAT_WOUNDED_DAMAGE_MULTIPLIER; }
    // Linux XP2 RVA 0x2be2460
    [[nodiscard]] std::int32_t COMBAT_WOUNDED_DISTRICT_DAMAGE_MULTIPLIER() const { return m_COMBAT_WOUNDED_DISTRICT_DAMAGE_MULTIPLIER; }
    // Linux XP2 RVA 0x299ded0
    [[nodiscard]] std::int32_t COMMEMORATE_BASE_CHOICES_ALLOWED() const { return m_COMMEMORATE_BASE_CHOICES_ALLOWED; }
    // Linux XP2 RVA 0x299e3b0
    [[nodiscard]] std::int32_t COMMEMORATE_OPTIONS_MAX() const { return m_COMMEMORATE_OPTIONS_MAX; }
    // Linux XP2 RVA 0x264caf0
    [[nodiscard]] std::int32_t CORPORATION_NUM_REQUIRED_RESOURCES() const { return m_CORPORATION_NUM_REQUIRED_RESOURCES; }
    // Linux XP2 RVA 0x2883080
    [[nodiscard]] std::int32_t CULTURE_COST_FIRST_PLOT() const { return m_CULTURE_COST_FIRST_PLOT; }
    // Linux XP2 RVA 0x2883090
    [[nodiscard]] float CULTURE_COST_LATER_PLOT_EXPONENT() const { return m_CULTURE_COST_LATER_PLOT_EXPONENT; }
    // Linux XP2 RVA 0x28830a0
    [[nodiscard]] std::int32_t CULTURE_COST_LATER_PLOT_MULTIPLIER() const { return m_CULTURE_COST_LATER_PLOT_MULTIPLIER; }
    // Linux XP2 RVA 0x289c460
    [[nodiscard]] std::int32_t CULTURE_PERCENTAGE_YIELD_PER_POP() const { return m_CULTURE_PERCENTAGE_YIELD_PER_POP; }
    // Linux XP2 RVA 0x299d830
    [[nodiscard]] std::int32_t DARK_AGE_SCORE_BASE_THRESHOLD() const { return m_DARK_AGE_SCORE_BASE_THRESHOLD; }
    // Linux XP2 RVA 0x242d280
    [[nodiscard]] std::int32_t DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED() const { return m_DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED; }
    // Linux XP2 RVA 0x242d270
    [[nodiscard]] std::int32_t DIPLOMACY_ADJACENT_EMPIRE_RANGE() const { return m_DIPLOMACY_ADJACENT_EMPIRE_RANGE; }
    // Linux XP2 RVA 0x206dea0
    [[nodiscard]] std::int32_t DIPLOMACY_ALLIANCE_TIME_LIMIT() const { return m_DIPLOMACY_ALLIANCE_TIME_LIMIT; }
    // Linux XP2 RVA 0x29880f0
    [[nodiscard]] std::int32_t DIPLOMACY_DECLARED_FRIENDSHIP_TIME_LIMIT() const { return m_DIPLOMACY_DECLARED_FRIENDSHIP_TIME_LIMIT; }
    // Linux XP2 RVA 0x27474e0
    [[nodiscard]] std::int32_t DIPLOMACY_DENOUNCE_TIME_LIMIT() const { return m_DIPLOMACY_DENOUNCE_TIME_LIMIT; }
    // Linux XP2 RVA 0x2ab6d80
    [[nodiscard]] std::int32_t DIPLOMACY_DENOUNCE_WAR_DELAY() const { return m_DIPLOMACY_DENOUNCE_WAR_DELAY; }
    // Linux XP2 RVA 0x2ab6d70
    [[nodiscard]] std::int32_t DIPLOMACY_EARLIEST_MAJOR_DOW_TURN() const { return m_DIPLOMACY_EARLIEST_MAJOR_DOW_TURN; }
    // Linux XP2 RVA 0x2b536e0
    [[nodiscard]] std::int32_t DIPLOMACY_FIRST_MEET_HOSPITALITY_DISTANCE() const { return m_DIPLOMACY_FIRST_MEET_HOSPITALITY_DISTANCE; }
    // Linux XP2 RVA 0x2adcd80
    [[nodiscard]] std::int32_t DIPLOMACY_MAXIMUM_LOPSIDED_DEAL_MODIFIER() const { return m_DIPLOMACY_MAXIMUM_LOPSIDED_DEAL_MODIFIER; }
    // Linux XP2 RVA 0x27474d0
    [[nodiscard]] std::int32_t DIPLOMACY_PEACE_MIN_TURNS() const { return m_DIPLOMACY_PEACE_MIN_TURNS; }
    // Linux XP2 RVA 0x2ab7350
    [[nodiscard]] std::int32_t DIPLOMACY_RESEARCH_AGREEMENT_BEAKER_PERCENTAGE() const { return m_DIPLOMACY_RESEARCH_AGREEMENT_BEAKER_PERCENTAGE; }
    // Linux XP2 RVA 0x2c76230
    [[nodiscard]] std::int32_t DIPLOMACY_SIGNIFICANTLY_LOPSIDED_DEAL() const { return m_DIPLOMACY_SIGNIFICANTLY_LOPSIDED_DEAL; }
    // Linux XP2 RVA 0x206e1f0
    [[nodiscard]] std::int32_t DIPLOMACY_VISIBILITY_TO_SEE_THREAT() const { return m_DIPLOMACY_VISIBILITY_TO_SEE_THREAT; }
    // Linux XP2 RVA 0x206e210
    [[nodiscard]] std::int32_t DIPLOMACY_VISIBILITY_TO_SEE_TRUST() const { return m_DIPLOMACY_VISIBILITY_TO_SEE_TRUST; }
    // Linux XP2 RVA 0x2ab6de0
    [[nodiscard]] bool DIPLOMACY_WAR_LAST_FOREVER() const { return m_DIPLOMACY_WAR_LAST_FOREVER; }
    // Linux XP2 RVA 0x2ab6df0
    [[nodiscard]] std::int32_t DIPLOMACY_WAR_MIN_TURNS() const { return m_DIPLOMACY_WAR_MIN_TURNS; }
    // Linux XP2 RVA 0x285fce0
    [[nodiscard]] std::int32_t DISTRICT_POPULATION_REQUIRED_PER() const { return m_DISTRICT_POPULATION_REQUIRED_PER; }
    // Linux XP2 RVA 0x2bf6b90
    [[nodiscard]] std::int32_t DROUGHT_FOOD_LOSS_PER_TILE() const { return m_DROUGHT_FOOD_LOSS_PER_TILE; }
    // Linux XP2 RVA 0x2be5c50
    [[nodiscard]] std::int32_t EMERGENCY_FAVOR() const { return m_EMERGENCY_FAVOR; }
    // Linux XP2 RVA 0x2be5c40
    [[nodiscard]] std::int32_t EMERGENCY_GOLD_PER_MEMBER_PER_ERA() const { return m_EMERGENCY_GOLD_PER_MEMBER_PER_ERA; }
    // Linux XP2 RVA 0x2bea370
    [[nodiscard]] std::int32_t ESPIONAGE_BONUS_GAIN_SOURCES() const { return m_ESPIONAGE_BONUS_GAIN_SOURCES; }
    // Linux XP2 RVA 0x2af4df0
    [[nodiscard]] std::int32_t ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER() const { return m_ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER; }
    // Linux XP2 RVA 0x2bea340
    [[nodiscard]] std::int32_t ESPIONAGE_MAX_LEVEL() const { return m_ESPIONAGE_MAX_LEVEL; }
    // Linux XP2 RVA 0x2bea150
    [[nodiscard]] std::int32_t ESPIONAGE_MISSION_LENGTH_REDUCTION_CULTURAL_DOMINANCE() const { return m_ESPIONAGE_MISSION_LENGTH_REDUCTION_CULTURAL_DOMINANCE; }
    // Linux XP2 RVA 0x2b07d30
    [[nodiscard]] std::int32_t EXPERIENCE_ACTIVATE_GOODY_HUT() const { return m_EXPERIENCE_ACTIVATE_GOODY_HUT; }
    // Linux XP2 RVA 0x2be21e0
    [[nodiscard]] std::int32_t EXPERIENCE_BARB_SOFT_CAP() const { return m_EXPERIENCE_BARB_SOFT_CAP; }
    // Linux XP2 RVA 0x2be2200
    [[nodiscard]] std::int32_t EXPERIENCE_CITY_CAPTURED() const { return m_EXPERIENCE_CITY_CAPTURED; }
    // Linux XP2 RVA 0x2be2250
    [[nodiscard]] std::int32_t EXPERIENCE_COMBAT_ATTACKER_BONUS() const { return m_EXPERIENCE_COMBAT_ATTACKER_BONUS; }
    // Linux XP2 RVA 0x2be2240
    [[nodiscard]] std::int32_t EXPERIENCE_COMBAT_RANGED() const { return m_EXPERIENCE_COMBAT_RANGED; }
    // Linux XP2 RVA 0x2be21f0
    [[nodiscard]] std::int32_t EXPERIENCE_DISTRICT_VS_UNIT() const { return m_EXPERIENCE_DISTRICT_VS_UNIT; }
    // Linux XP2 RVA 0x2be2230
    [[nodiscard]] std::int32_t EXPERIENCE_KILL_BONUS() const { return m_EXPERIENCE_KILL_BONUS; }
    // Linux XP2 RVA 0x2be21d0
    [[nodiscard]] std::int32_t EXPERIENCE_MAX_BARB_LEVEL() const { return m_EXPERIENCE_MAX_BARB_LEVEL; }
    // Linux XP2 RVA 0x2be2260
    [[nodiscard]] std::int32_t EXPERIENCE_MAXIMUM_ONE_COMBAT() const { return m_EXPERIENCE_MAXIMUM_ONE_COMBAT; }
    // Linux XP2 RVA 0x2c19280
    [[nodiscard]] std::int32_t EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER() const { return m_EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER; }
    // Linux XP2 RVA 0x2be2220
    [[nodiscard]] std::int32_t EXPERIENCE_NOT_COMBAT_RANGED() const { return m_EXPERIENCE_NOT_COMBAT_RANGED; }
    // Linux XP2 RVA 0x21d6330
    [[nodiscard]] std::int32_t EXPERIENCE_PROMOTE_HEALED() const { return m_EXPERIENCE_PROMOTE_HEALED; }
    // Linux XP2 RVA 0x2c48080
    [[nodiscard]] std::int32_t EXPERIENCE_REVEAL_NATURAL_WONDER() const { return m_EXPERIENCE_REVEAL_NATURAL_WONDER; }
    // Linux XP2 RVA 0x2be2210
    [[nodiscard]] std::int32_t EXPERIENCE_UNIT_VS_DISTRICT_NOT_CITY_CAPTURED() const { return m_EXPERIENCE_UNIT_VS_DISTRICT_NOT_CITY_CAPTURED; }
    // Linux XP2 RVA 0x2b14700
    [[nodiscard]] float FAITH_PER_UNUSED_GREAT_PERSON_POINT() const { return m_FAITH_PER_UNUSED_GREAT_PERSON_POINT; }
    // Linux XP2 RVA 0x2c4f090
    [[nodiscard]] std::int32_t FAVOR_CO2_DIVISOR() const { return m_FAVOR_CO2_DIVISOR; }
    // Linux XP2 RVA 0x2c4f0b0
    [[nodiscard]] std::int32_t FAVOR_CO2_MAXIMUM() const { return m_FAVOR_CO2_MAXIMUM; }
    // Linux XP2 RVA 0x2c4f0a0
    [[nodiscard]] std::int32_t FAVOR_CO2_MINIMUM() const { return m_FAVOR_CO2_MINIMUM; }
    // Linux XP2 RVA 0x203b5c0
    [[nodiscard]] std::int32_t FAVOR_COST_FOR_EMERGENCY() const { return m_FAVOR_COST_FOR_EMERGENCY; }
    // Linux XP2 RVA 0x2ab7800
    [[nodiscard]] std::int32_t FAVOR_FOR_LIBERATE_CITY_STATE() const { return m_FAVOR_FOR_LIBERATE_CITY_STATE; }
    // Linux XP2 RVA 0x2ab77b0
    [[nodiscard]] std::int32_t FAVOR_FOR_LIBERATE_PLAYER_CITY() const { return m_FAVOR_FOR_LIBERATE_PLAYER_CITY; }
    // Linux XP2 RVA 0x2ab77c0
    [[nodiscard]] std::int32_t FAVOR_FOR_REVIVE_PLAYER() const { return m_FAVOR_FOR_REVIVE_PLAYER; }
    // Linux XP2 RVA 0x2c4f060
    [[nodiscard]] std::int32_t FAVOR_GRIEVANCES_DIVISOR() const { return m_FAVOR_GRIEVANCES_DIVISOR; }
    // Linux XP2 RVA 0x2c4f080
    [[nodiscard]] std::int32_t FAVOR_GRIEVANCES_MAXIMUM() const { return m_FAVOR_GRIEVANCES_MAXIMUM; }
    // Linux XP2 RVA 0x2c4f070
    [[nodiscard]] std::int32_t FAVOR_GRIEVANCES_MINIMUM() const { return m_FAVOR_GRIEVANCES_MINIMUM; }
    // Linux XP2 RVA 0x2c4f050
    [[nodiscard]] std::int32_t FAVOR_GRIEVANCES_START() const { return m_FAVOR_GRIEVANCES_START; }
    // Linux XP2 RVA 0x2c4f0c0
    [[nodiscard]] std::int32_t FAVOR_PER_OWNED_ORIGINAL_CAPITAL() const { return m_FAVOR_PER_OWNED_ORIGINAL_CAPITAL; }
    // Linux XP2 RVA 0x2be2320
    [[nodiscard]] std::int32_t FORTIFY_BONUS_PER_TURN() const { return m_FORTIFY_BONUS_PER_TURN; }
    // Linux XP2 RVA 0x2c1c170
    [[nodiscard]] std::int32_t FORTIFY_TURN_MAX() const { return m_FORTIFY_TURN_MAX; }
    // Linux XP2 RVA 0x2d12e30
    [[nodiscard]] std::int32_t FRESH_WATER_FERTILITY() const { return m_FRESH_WATER_FERTILITY; }
    // Linux XP2 RVA 0x21d67d0
    [[nodiscard]] std::int32_t GAME_COST_ESCALATION() const { return m_GAME_COST_ESCALATION; }
    // Linux XP2 RVA 0x2a81330
    [[nodiscard]] std::int32_t GOLD_EQUIVALENT_OTHER_YIELDS() const { return m_GOLD_EQUIVALENT_OTHER_YIELDS; }
    // Linux XP2 RVA 0x2b9c980
    [[nodiscard]] std::int32_t GOLD_INTEREST_MAX_PER_TURN() const { return m_GOLD_INTEREST_MAX_PER_TURN; }
    // Linux XP2 RVA 0x2b9ca20
    [[nodiscard]] std::int32_t GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE() const { return m_GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE; }
    // Linux XP2 RVA 0x2b9ca40
    [[nodiscard]] std::int32_t GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE() const { return m_GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE; }
    // Linux XP2 RVA 0x2b9ca30
    [[nodiscard]] std::int32_t GOLD_NEGATIVE_BALANCE_SUBSEQUENT_AMENITY_LOSS() const { return m_GOLD_NEGATIVE_BALANCE_SUBSEQUENT_AMENITY_LOSS; }
    // Linux XP2 RVA 0x2b9ca50
    [[nodiscard]] std::int32_t GOLD_NEGATIVE_BALANCE_SUBSEQUENT_DISBAND_UNIT() const { return m_GOLD_NEGATIVE_BALANCE_SUBSEQUENT_DISBAND_UNIT; }
    // Linux XP2 RVA 0x289c480
    [[nodiscard]] std::int32_t GOLD_PERCENTAGE_YIELD_PER_UNASSIGNED_POP() const { return m_GOLD_PERCENTAGE_YIELD_PER_UNASSIGNED_POP; }
    // Linux XP2 RVA 0x2be5950
    [[nodiscard]] std::int32_t GOLD_PURCHASE_MULTIPLIER() const { return m_GOLD_PURCHASE_MULTIPLIER; }
    // Linux XP2 RVA 0x299d820
    [[nodiscard]] std::int32_t GOLDEN_AGE_SCORE_BASE_THRESHOLD() const { return m_GOLDEN_AGE_SCORE_BASE_THRESHOLD; }
    // Linux XP2 RVA 0x2a80f90
    [[nodiscard]] std::int32_t GOVERNMENT_BASE_ANARCHY_TURNS() const { return m_GOVERNMENT_BASE_ANARCHY_TURNS; }
    // Linux XP2 RVA 0x2b0db20
    [[nodiscard]] std::int32_t GOVERNOR_BASE_TURNS_TO_ESTABLISH() const { return m_GOVERNOR_BASE_TURNS_TO_ESTABLISH; }
    // Linux XP2 RVA 0x2ab88e0
    [[nodiscard]] std::int32_t GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE() const { return m_GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE; }
    // Linux XP2 RVA 0x2ab7430
    [[nodiscard]] std::int32_t GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST() const { return m_GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST; }
    // Linux XP2 RVA 0x2ab7340
    [[nodiscard]] std::int32_t GRIEVANCES_FOR_DENOUNCEMENT() const { return m_GRIEVANCES_FOR_DENOUNCEMENT; }
    // Linux XP2 RVA 0x2ab77a0
    [[nodiscard]] std::int32_t GRIEVANCES_HAVE_ENVOYS_CITY_STATE_DOW() const { return m_GRIEVANCES_HAVE_ENVOYS_CITY_STATE_DOW; }
    // Linux XP2 RVA 0x29889f0
    [[nodiscard]] std::int32_t GRIEVANCES_POSSESS_CAPITAL_PER_TURN() const { return m_GRIEVANCES_POSSESS_CAPITAL_PER_TURN; }
    // Linux XP2 RVA 0x2988a00
    [[nodiscard]] std::int32_t GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN() const { return m_GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN; }
    // Linux XP2 RVA 0x2ab7790
    [[nodiscard]] std::int32_t GRIEVANCES_SUZERAIN_CITY_STATE_DOW() const { return m_GRIEVANCES_SUZERAIN_CITY_STATE_DOW; }
    // Linux XP2 RVA 0x2be5960
    [[nodiscard]] std::int32_t HARVEST_IMPROVED_DEGRADATION() const { return m_HARVEST_IMPROVED_DEGRADATION; }
    // Linux XP2 RVA 0x2be5970
    [[nodiscard]] std::int32_t HARVEST_PILLAGED_DEGRADATION() const { return m_HARVEST_PILLAGED_DEGRADATION; }
    // Linux XP2 RVA 0x269eeb0
    [[nodiscard]] std::int32_t HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD() const { return m_HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD; }
    // Linux XP2 RVA 0x269ede0
    [[nodiscard]] std::int32_t HERO_AI_DISCOVERY_MIN_TURN_STANDARD() const { return m_HERO_AI_DISCOVERY_MIN_TURN_STANDARD; }
    // Linux XP2 RVA 0x269edf0
    [[nodiscard]] std::int32_t HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD() const { return m_HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD; }
    // Linux XP2 RVA 0x269ee20
    [[nodiscard]] std::int32_t HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE() const { return m_HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE; }
    // Linux XP2 RVA 0x269ee10
    [[nodiscard]] std::int32_t HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN() const { return m_HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN; }
    // Linux XP2 RVA 0x269ee00
    [[nodiscard]] std::int32_t HERO_DISCOVER_CHANCE_GOODY_HUT() const { return m_HERO_DISCOVER_CHANCE_GOODY_HUT; }
    // Linux XP2 RVA 0x269ee40
    [[nodiscard]] std::int32_t HERO_DISCOVER_CHANCE_NATURAL_WONDER() const { return m_HERO_DISCOVER_CHANCE_NATURAL_WONDER; }
    // Linux XP2 RVA 0x269ee30
    [[nodiscard]] std::int32_t HERO_DISCOVER_CHANCE_NEW_CONTINENT() const { return m_HERO_DISCOVER_CHANCE_NEW_CONTINENT; }
    // Linux XP2 RVA 0x265b150
    [[nodiscard]] std::int32_t HERO_LOST_CLAIM_SALVAGE_PERCENT() const { return m_HERO_LOST_CLAIM_SALVAGE_PERCENT; }
    // Linux XP2 RVA 0x265a600
    [[nodiscard]] std::int32_t HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD() const { return m_HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD; }
    // Linux XP2 RVA 0x28790c0
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_CITY_STATES() const { return m_IDENTITY_PER_TURN_FROM_CITY_STATES; }
    // Linux XP2 RVA 0x28790b0
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_FREE_CITIES() const { return m_IDENTITY_PER_TURN_FROM_FREE_CITIES; }
    // Linux XP2 RVA 0x2879080
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_HIGHEST_INFLUENCE_TOKENS_PER_TOKEN() const { return m_IDENTITY_PER_TURN_FROM_HIGHEST_INFLUENCE_TOKENS_PER_TOKEN; }
    // Linux XP2 RVA 0x2879000
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_MARTIAL_LAW() const { return m_IDENTITY_PER_TURN_FROM_MARTIAL_LAW; }
    // Linux XP2 RVA 0x2879040
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_OCCUPATION_MAX() const { return m_IDENTITY_PER_TURN_FROM_OCCUPATION_MAX; }
    // Linux XP2 RVA 0x2879030
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_OCCUPATION_MIN() const { return m_IDENTITY_PER_TURN_FROM_OCCUPATION_MIN; }
    // Linux XP2 RVA 0x2879020
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_OCCUPATION_MULTIPLIER() const { return m_IDENTITY_PER_TURN_FROM_OCCUPATION_MULTIPLIER; }
    // Linux XP2 RVA 0x2879090
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_ORIGINAL_OWNER_ON_FREE_CITY() const { return m_IDENTITY_PER_TURN_FROM_ORIGINAL_OWNER_ON_FREE_CITY; }
    // Linux XP2 RVA 0x28790a0
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_OWNER_BEFORE_OCCUPATION_ON_FREE_CITY() const { return m_IDENTITY_PER_TURN_FROM_OWNER_BEFORE_OCCUPATION_ON_FREE_CITY; }
    // Linux XP2 RVA 0x2879060
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_RELIGION_MATCHING_FOUNDED() const { return m_IDENTITY_PER_TURN_FROM_RELIGION_MATCHING_FOUNDED; }
    // Linux XP2 RVA 0x2879070
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_RELIGION_MISMATCHING_FOUNDED() const { return m_IDENTITY_PER_TURN_FROM_RELIGION_MISMATCHING_FOUNDED; }
    // Linux XP2 RVA 0x2879050
    [[nodiscard]] std::int32_t IDENTITY_PER_TURN_FROM_STARVATION() const { return m_IDENTITY_PER_TURN_FROM_STARVATION; }
    // Linux XP2 RVA 0x264cac0
    [[nodiscard]] std::int32_t INDUSTRY_NUM_REQUIRED_RESOURCES() const { return m_INDUSTRY_NUM_REQUIRED_RESOURCES; }
    // Linux XP2 RVA 0x2b25ad0
    [[nodiscard]] std::int32_t INFLUENCE_TOKENS_FREE_FOR_FIRST_PLAYER_MEET() const { return m_INFLUENCE_TOKENS_FREE_FOR_FIRST_PLAYER_MEET; }
    // Linux XP2 RVA 0x2b25cb0
    [[nodiscard]] std::int32_t INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN() const { return m_INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN; }
    // Linux XP2 RVA 0x2d027c0
    [[nodiscard]] std::int32_t LAKE_MAX_AREA_SIZE() const { return m_LAKE_MAX_AREA_SIZE; }
    // Linux XP2 RVA 0x2b25860
    [[nodiscard]] std::int32_t LEVY_MILITARY_PERCENT_OF_UNIT_PURCHASE_COST() const { return m_LEVY_MILITARY_PERCENT_OF_UNIT_PURCHASE_COST; }
    // Linux XP2 RVA 0x214f130
    [[nodiscard]] std::int32_t LEVY_MILITARY_TURN_DURATION() const { return m_LEVY_MILITARY_TURN_DURATION; }
    // Linux XP2 RVA 0x2878d70
    [[nodiscard]] std::int32_t LOYALTY_AFTER_TRANSFERRED_BY_COMBAT() const { return m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT; }
    // Linux XP2 RVA 0x2878d50
    [[nodiscard]] std::int32_t LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_ORIGINAL_OWNER() const { return m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_ORIGINAL_OWNER; }
    // Linux XP2 RVA 0x2878d60
    [[nodiscard]] std::int32_t LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_OWNER_BEFORE_OCCUPATION() const { return m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_OWNER_BEFORE_OCCUPATION; }
    // Linux XP2 RVA 0x2878d90
    [[nodiscard]] std::int32_t LOYALTY_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY() const { return m_LOYALTY_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY; }
    // Linux XP2 RVA 0x2878d80
    [[nodiscard]] std::int32_t LOYALTY_AFTER_TRANSFERRED_BY_LIBERATION() const { return m_LOYALTY_AFTER_TRANSFERRED_BY_LIBERATION; }
    // Linux XP2 RVA 0x2a6c660
    [[nodiscard]] float LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER() const { return m_LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER; }
    // Linux XP2 RVA 0x24298a0
    [[nodiscard]] std::int32_t LOYALTY_MAXIMUM() const { return m_LOYALTY_MAXIMUM; }
    // Linux XP2 RVA 0x21d66b0
    [[nodiscard]] std::int32_t LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY() const { return m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY; }
    // Linux XP2 RVA 0x2878f90
    [[nodiscard]] float LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_RATIO() const { return m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_RATIO; }
    // Linux XP2 RVA 0x2878f80
    [[nodiscard]] std::int32_t LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_LOYALTY() const { return m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_LOYALTY; }
    // Linux XP2 RVA 0x2878fa0
    [[nodiscard]] float LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_RATIO() const { return m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_RATIO; }
    // Linux XP2 RVA 0x2878ca0
    [[nodiscard]] std::int32_t LOYALTY_START() const { return m_LOYALTY_START; }
    // Linux XP2 RVA 0x2be57f0
    [[nodiscard]] std::int32_t LUXURY_HAPPINESS_LOSS_PER_ERA() const { return m_LUXURY_HAPPINESS_LOSS_PER_ERA; }
    // Linux XP2 RVA 0x2be57e0
    [[nodiscard]] std::int32_t LUXURY_HAPPINESS_MINIMUM() const { return m_LUXURY_HAPPINESS_MINIMUM; }
    // Linux XP2 RVA 0x2d12e40
    [[nodiscard]] std::int32_t LUXURY_RESOURCE_FERTILITY() const { return m_LUXURY_RESOURCE_FERTILITY; }
    // Linux XP2 RVA 0x2b0d570
    [[nodiscard]] std::int32_t MAX_GOVERNOR_APPOINTMENTS() const { return m_MAX_GOVERNOR_APPOINTMENTS; }
    // Linux XP2 RVA 0x2100ad0
    [[nodiscard]] float MAYHEM_BUILDING_PILLAGED() const { return m_MAYHEM_BUILDING_PILLAGED; }
    // Linux XP2 RVA 0x2100b00
    [[nodiscard]] std::int32_t MAYHEM_CAPTURE_CIVILIAN() const { return m_MAYHEM_CAPTURE_CIVILIAN; }
    // Linux XP2 RVA 0x2100a50
    [[nodiscard]] float MAYHEM_CITY_DEATH() const { return m_MAYHEM_CITY_DEATH; }
    // Linux XP2 RVA 0x2100a70
    [[nodiscard]] float MAYHEM_CITY_DEATH_WITH_BARBARIANS() const { return m_MAYHEM_CITY_DEATH_WITH_BARBARIANS; }
    // Linux XP2 RVA 0x2100aa0
    [[nodiscard]] std::int32_t MAYHEM_DECLARATION_OF_WAR() const { return m_MAYHEM_DECLARATION_OF_WAR; }
    // Linux XP2 RVA 0x2100af0
    [[nodiscard]] std::int32_t MAYHEM_DENOUNCEMENT() const { return m_MAYHEM_DENOUNCEMENT; }
    // Linux XP2 RVA 0x2100a60
    [[nodiscard]] float MAYHEM_DISTRICT_DEATH() const { return m_MAYHEM_DISTRICT_DEATH; }
    // Linux XP2 RVA 0x2100a80
    [[nodiscard]] float MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS() const { return m_MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS; }
    // Linux XP2 RVA 0x2100ae0
    [[nodiscard]] float MAYHEM_IMPROVEMENT_PILLAGED() const { return m_MAYHEM_IMPROVEMENT_PILLAGED; }
    // Linux XP2 RVA 0x2100a90
    [[nodiscard]] float MAYHEM_NUCLEAR_LAUNCH() const { return m_MAYHEM_NUCLEAR_LAUNCH; }
    // Linux XP2 RVA 0x2100ac0
    [[nodiscard]] std::int32_t MAYHEM_PEACE() const { return m_MAYHEM_PEACE; }
    // Linux XP2 RVA 0x2100ab0
    [[nodiscard]] float MAYHEM_PLAYER_DESTROYED() const { return m_MAYHEM_PLAYER_DESTROYED; }
    // Linux XP2 RVA 0x21009c0
    [[nodiscard]] float MAYHEM_UNIT_COMBAT() const { return m_MAYHEM_UNIT_COMBAT; }
    // Linux XP2 RVA 0x2100a20
    [[nodiscard]] float MAYHEM_UNIT_COMBAT_WITH_BARBARIANS() const { return m_MAYHEM_UNIT_COMBAT_WITH_BARBARIANS; }
    // Linux XP2 RVA 0x2100a30
    [[nodiscard]] float MAYHEM_UNIT_DEATH() const { return m_MAYHEM_UNIT_DEATH; }
    // Linux XP2 RVA 0x2100a40
    [[nodiscard]] float MAYHEM_UNIT_DEATH_WITH_BARBARIANS() const { return m_MAYHEM_UNIT_DEATH_WITH_BARBARIANS; }
    // Linux XP2 RVA 0x264cf40
    [[nodiscard]] std::int32_t MONOPOLY_GOLD_BASE_AMOUNT() const { return m_MONOPOLY_GOLD_BASE_AMOUNT; }
    // Linux XP2 RVA 0x264cf90
    [[nodiscard]] std::int32_t MONOPOLY_GOLD_FROM_FOREIGN_TRADE() const { return m_MONOPOLY_GOLD_FROM_FOREIGN_TRADE; }
    // Linux XP2 RVA 0x264cf80
    [[nodiscard]] std::int32_t MONOPOLY_GOLD_MAX_AMOUNT() const { return m_MONOPOLY_GOLD_MAX_AMOUNT; }
    // Linux XP2 RVA 0x264cf60
    [[nodiscard]] std::int32_t MONOPOLY_GOLD_MED_AMOUNT() const { return m_MONOPOLY_GOLD_MED_AMOUNT; }
    // Linux XP2 RVA 0x21d6880
    [[nodiscard]] std::int32_t MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE() const { return m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE; }
    // Linux XP2 RVA 0x264cf70
    [[nodiscard]] std::int32_t MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MAX() const { return m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MAX; }
    // Linux XP2 RVA 0x264cf50
    [[nodiscard]] std::int32_t MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MED() const { return m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MED; }
    // Linux XP2 RVA 0x2d12e50
    [[nodiscard]] std::int32_t MOUNTAIN_ADJACENT_FERTILITY() const { return m_MOUNTAIN_ADJACENT_FERTILITY; }
    // Linux XP2 RVA 0x2beefc0
    [[nodiscard]] std::int32_t MOVEMENT_EMBARK_COST() const { return m_MOVEMENT_EMBARK_COST; }
    // Linux XP2 RVA 0x2beef90
    [[nodiscard]] std::int32_t MOVEMENT_PORTAL_COST() const { return m_MOVEMENT_PORTAL_COST; }
    // Linux XP2 RVA 0x2beef80
    [[nodiscard]] std::int32_t MOVEMENT_RIVER_COST() const { return m_MOVEMENT_RIVER_COST; }
    // Linux XP2 RVA 0x2c2c370
    [[nodiscard]] std::int32_t MOVEMENT_WHILE_EMBARKED_BASE() const { return m_MOVEMENT_WHILE_EMBARKED_BASE; }
    // Linux XP2 RVA 0x21d6500
    [[nodiscard]] std::int32_t NATIONAL_PARK_AMENITIES_OWNING_CITY() const { return m_NATIONAL_PARK_AMENITIES_OWNING_CITY; }
    // Linux XP2 RVA 0x2b9c890
    [[nodiscard]] std::int32_t NATIONAL_PARK_GOLD_YIELD_PER_TOURISM() const { return m_NATIONAL_PARK_GOLD_YIELD_PER_TOURISM; }
    // Linux XP2 RVA 0x2a092c0
    [[nodiscard]] std::int32_t NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES() const { return m_NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES; }
    // Linux XP2 RVA 0x2d12e60
    [[nodiscard]] std::int32_t NATURAL_WONDER_ADJACENT_FERTILITY() const { return m_NATURAL_WONDER_ADJACENT_FERTILITY; }
    // Linux XP2 RVA 0x299de50
    [[nodiscard]] std::int32_t NEXT_ERA_TURN_COUNTDOWN() const { return m_NEXT_ERA_TURN_COUNTDOWN; }
    // Linux XP2 RVA 0x2bcadb0
    [[nodiscard]] std::int32_t OCEAN_MIN_WATER_SIZE() const { return m_OCEAN_MIN_WATER_SIZE; }
    // Linux XP2 RVA 0x2878fb0
    [[nodiscard]] std::int32_t OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_DOMESTIC_CITY() const { return m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_DOMESTIC_CITY; }
    // Linux XP2 RVA 0x2879170
    [[nodiscard]] std::int32_t OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_FOREIGN_CITY() const { return m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_FOREIGN_CITY; }
    // Linux XP2 RVA 0x2878fc0
    [[nodiscard]] std::int32_t OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_DOMESTIC_CITY() const { return m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_DOMESTIC_CITY; }
    // Linux XP2 RVA 0x2879180
    [[nodiscard]] std::int32_t OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_FOREIGN_CITY() const { return m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_FOREIGN_CITY; }
    // Linux XP2 RVA 0x2d8de50
    [[nodiscard]] std::int32_t PARADROP_LONG_RANGE() const { return m_PARADROP_LONG_RANGE; }
    // Linux XP2 RVA 0x2d8de40
    [[nodiscard]] std::int32_t PARADROP_SHORT_RANGE() const { return m_PARADROP_SHORT_RANGE; }
    // Linux XP2 RVA 0x2be2580
    [[nodiscard]] std::int32_t PILLAGE_ADVANCED_MOVEMENT_COST() const { return m_PILLAGE_ADVANCED_MOVEMENT_COST; }
    // Linux XP2 RVA 0x28607c0
    [[nodiscard]] std::int32_t PILLAGE_BUILDING_REPAIR_PERCENT() const { return m_PILLAGE_BUILDING_REPAIR_PERCENT; }
    // Linux XP2 RVA 0x2be2590
    [[nodiscard]] std::int32_t PILLAGE_MOVEMENT_COST() const { return m_PILLAGE_MOVEMENT_COST; }
    // Linux XP2 RVA 0x28897b0
    [[nodiscard]] std::int32_t PLOT_BUY_BASE_COST() const { return m_PLOT_BUY_BASE_COST; }
    // Linux XP2 RVA 0x29aaad0
    [[nodiscard]] std::int32_t PLOT_CONTAMINATION_DAMAGE_BASE() const { return m_PLOT_CONTAMINATION_DAMAGE_BASE; }
    // Linux XP2 RVA 0x28897a0
    [[nodiscard]] std::int32_t PLOT_INFLUENCE_DISTANCE_DIVISOR() const { return m_PLOT_INFLUENCE_DISTANCE_DIVISOR; }
    // Linux XP2 RVA 0x28830d0
    [[nodiscard]] std::int32_t PLOT_INFLUENCE_DISTANCE_MULTIPLIER() const { return m_PLOT_INFLUENCE_DISTANCE_MULTIPLIER; }
    // Linux XP2 RVA 0x2883100
    [[nodiscard]] std::int32_t PLOT_INFLUENCE_IMPROVEMENT_COST() const { return m_PLOT_INFLUENCE_IMPROVEMENT_COST; }
    // Linux XP2 RVA 0x28830c0
    [[nodiscard]] std::int32_t PLOT_INFLUENCE_MAX_ACQUIRE_DISTANCE() const { return m_PLOT_INFLUENCE_MAX_ACQUIRE_DISTANCE; }
    // Linux XP2 RVA 0x2883120
    [[nodiscard]] std::int32_t PLOT_INFLUENCE_NW_COST() const { return m_PLOT_INFLUENCE_NW_COST; }
    // Linux XP2 RVA 0x2883110
    [[nodiscard]] std::int32_t PLOT_INFLUENCE_RESOURCE_COST() const { return m_PLOT_INFLUENCE_RESOURCE_COST; }
    // Linux XP2 RVA 0x28830e0
    [[nodiscard]] std::int32_t PLOT_INFLUENCE_RING_COST() const { return m_PLOT_INFLUENCE_RING_COST; }
    // Linux XP2 RVA 0x28830f0
    [[nodiscard]] std::int32_t PLOT_INFLUENCE_WATER_COST() const { return m_PLOT_INFLUENCE_WATER_COST; }
    // Linux XP2 RVA 0x2883130
    [[nodiscard]] std::int32_t PLOT_INFLUENCE_YIELD_POINT_COST() const { return m_PLOT_INFLUENCE_YIELD_POINT_COST; }
    // Linux XP2 RVA 0x2807b10
    [[nodiscard]] std::uint32_t PLOT_UNIT_LIMIT() const { return m_PLOT_UNIT_LIMIT; }
    // Linux XP2 RVA 0x2702d00
    [[nodiscard]] std::int32_t PLOT_WATER_DAMAGE_BASE() const { return m_PLOT_WATER_DAMAGE_BASE; }
    // Linux XP2 RVA 0x2889730
    [[nodiscard]] std::int32_t PURCHASE_DIVISOR() const { return m_PURCHASE_DIVISOR; }
    // Linux XP2 RVA 0x2dd94a0
    [[nodiscard]] std::int32_t RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST() const { return m_RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST; }
    // Linux XP2 RVA 0x2a133b0
    [[nodiscard]] std::int32_t RANDOM_EVENT_START_TURN() const { return m_RANDOM_EVENT_START_TURN; }
    // Linux XP2 RVA 0x2ae4710
    [[nodiscard]] std::int32_t RELIGION_HEALING_MULTIPLIER() const { return m_RELIGION_HEALING_MULTIPLIER; }
    // Linux XP2 RVA 0x2d9f000
    [[nodiscard]] std::int32_t RELIGION_INITIAL_BELIEFS() const { return m_RELIGION_INITIAL_BELIEFS; }
    // Linux XP2 RVA 0x2a179c0
    [[nodiscard]] std::int32_t RELIGION_PANTHEON_MIN_FAITH() const { return m_RELIGION_PANTHEON_MIN_FAITH; }
    // Linux XP2 RVA 0x2a17da0
    [[nodiscard]] std::int32_t RELIGION_SPREAD_ADJACENT_CITY_DISTANCE() const { return m_RELIGION_SPREAD_ADJACENT_CITY_DISTANCE; }
    // Linux XP2 RVA 0x28c5320
    [[nodiscard]] std::int32_t RELIGION_SPREAD_ADJACENT_PER_TURN_PRESSURE() const { return m_RELIGION_SPREAD_ADJACENT_PER_TURN_PRESSURE; }
    // Linux XP2 RVA 0x28c5300
    [[nodiscard]] std::int32_t RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP() const { return m_RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP; }
    // Linux XP2 RVA 0x2b625e0
    [[nodiscard]] std::int32_t RELIGION_SPREAD_COMBAT_VICTORY() const { return m_RELIGION_SPREAD_COMBAT_VICTORY; }
    // Linux XP2 RVA 0x28c5350
    [[nodiscard]] std::int32_t RELIGION_SPREAD_HOLY_CITY_PRESSURE_MULTIPLIER() const { return m_RELIGION_SPREAD_HOLY_CITY_PRESSURE_MULTIPLIER; }
    // Linux XP2 RVA 0x28c5310
    [[nodiscard]] std::int32_t RELIGION_SPREAD_HOLY_CITY_PRESSURE_PER_POP() const { return m_RELIGION_SPREAD_HOLY_CITY_PRESSURE_PER_POP; }
    // Linux XP2 RVA 0x28c5360
    [[nodiscard]] std::int32_t RELIGION_SPREAD_HOLY_SITE_PRESSURE_MULTIPLIER() const { return m_RELIGION_SPREAD_HOLY_SITE_PRESSURE_MULTIPLIER; }
    // Linux XP2 RVA 0x2b624a0
    [[nodiscard]] std::int32_t RELIGION_SPREAD_RANGE_COMBAT_VICTORY() const { return m_RELIGION_SPREAD_RANGE_COMBAT_VICTORY; }
    // Linux XP2 RVA 0x2b625f0
    [[nodiscard]] std::int32_t RELIGION_SPREAD_RANGE_UNIT_CAPTURE() const { return m_RELIGION_SPREAD_RANGE_UNIT_CAPTURE; }
    // Linux XP2 RVA 0x2dadad0
    [[nodiscard]] std::int32_t RELIGION_SPREAD_STRENGTH_MULTIPLIER() const { return m_RELIGION_SPREAD_STRENGTH_MULTIPLIER; }
    // Linux XP2 RVA 0x2c0d7d0
    [[nodiscard]] float RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_DESTINATION() const { return m_RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_DESTINATION; }
    // Linux XP2 RVA 0x2c0d7b0
    [[nodiscard]] float RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_ORIGIN() const { return m_RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_ORIGIN; }
    // Linux XP2 RVA 0x2b62600
    [[nodiscard]] std::int32_t RELIGION_SPREAD_UNIT_CAPTURE() const { return m_RELIGION_SPREAD_UNIT_CAPTURE; }
    // Linux XP2 RVA 0x2d12e70
    [[nodiscard]] std::int32_t RIVER_FERTILITY() const { return m_RIVER_FERTILITY; }
    // Linux XP2 RVA 0x2bf3cb0
    [[nodiscard]] std::int32_t ROCK_BAND_MAX_LEVEL() const { return m_ROCK_BAND_MAX_LEVEL; }
    // Linux XP2 RVA 0x2bf3da0
    [[nodiscard]] std::int32_t ROCK_BAND_MAX_PROMOTIONS() const { return m_ROCK_BAND_MAX_PROMOTIONS; }
    // Linux XP2 RVA 0x289c450
    [[nodiscard]] std::int32_t SCIENCE_PERCENTAGE_YIELD_PER_POP() const { return m_SCIENCE_PERCENTAGE_YIELD_PER_POP; }
    // Linux XP2 RVA 0x2b85660
    [[nodiscard]] std::int32_t SCIENCE_VICTORY_POINTS_REQUIRED() const { return m_SCIENCE_VICTORY_POINTS_REQUIRED; }
    // Linux XP2 RVA 0x2ab7770
    [[nodiscard]] std::int32_t SHARE_WAR_GRIEVANCES_ALLY() const { return m_SHARE_WAR_GRIEVANCES_ALLY; }
    // Linux XP2 RVA 0x2ab7780
    [[nodiscard]] std::int32_t SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS() const { return m_SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS; }
    // Linux XP2 RVA 0x2ab7760
    [[nodiscard]] std::int32_t SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT() const { return m_SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT; }
    // Linux XP2 RVA 0x2d12e80
    [[nodiscard]] std::int32_t SNOW_ICE_FERTILITY() const { return m_SNOW_ICE_FERTILITY; }
    // Linux XP2 RVA 0x2d13190
    [[nodiscard]] std::int32_t START_DISTANCE_FERTILITY_EXCLUSION_ZONE() const { return m_START_DISTANCE_FERTILITY_EXCLUSION_ZONE; }
    // Linux XP2 RVA 0x2d130e0
    [[nodiscard]] std::int32_t START_DISTANCE_MAJOR_CIVILIZATION() const { return m_START_DISTANCE_MAJOR_CIVILIZATION; }
    // Linux XP2 RVA 0x2d12ea0
    [[nodiscard]] std::int32_t STRATEGIC_RESOURCE_FERTILITY() const { return m_STRATEGIC_RESOURCE_FERTILITY; }
    // Linux XP2 RVA 0x2d12eb0
    [[nodiscard]] std::int32_t STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_ADDITIONAL() const { return m_STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_ADDITIONAL; }
    // Linux XP2 RVA 0x2d12ec0
    [[nodiscard]] std::int32_t STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_RANGE() const { return m_STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_RANGE; }
    // Linux XP2 RVA 0x21d5900
    [[nodiscard]] std::int32_t STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE() const { return m_STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE; }
    // Linux XP2 RVA 0x2bcd3d0
    [[nodiscard]] std::int32_t STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT() const { return m_STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT; }
    // Linux XP2 RVA 0x2bcd3e0
    [[nodiscard]] std::int32_t STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE() const { return m_STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE; }
    // Linux XP2 RVA 0x2bcd3f0
    [[nodiscard]] std::int32_t STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT() const { return m_STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT; }
    // Linux XP2 RVA 0x2bcd410
    [[nodiscard]] std::int32_t STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_HEALING() const { return m_STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_HEALING; }
    // Linux XP2 RVA 0x2bcd400
    [[nodiscard]] std::int32_t STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING() const { return m_STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING; }
    // Linux XP2 RVA 0x278e9c0
    [[nodiscard]] std::int32_t THRESHOLD_SHIFT_PER_ANARCHY() const { return m_THRESHOLD_SHIFT_PER_ANARCHY; }
    // Linux XP2 RVA 0x2127be0
    [[nodiscard]] std::int32_t THRESHOLD_SHIFT_PER_CITY() const { return m_THRESHOLD_SHIFT_PER_CITY; }
    // Linux XP2 RVA 0x299e410
    [[nodiscard]] std::int32_t THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_CIVIC() const { return m_THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_CIVIC; }
    // Linux XP2 RVA 0x299e3f0
    [[nodiscard]] std::int32_t THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_TECH() const { return m_THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_TECH; }
    // Linux XP2 RVA 0x299e420
    [[nodiscard]] std::int32_t THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_CIVIC() const { return m_THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_CIVIC; }
    // Linux XP2 RVA 0x299e400
    [[nodiscard]] std::int32_t THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_TECH() const { return m_THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_TECH; }
    // Linux XP2 RVA 0x21d68f0
    [[nodiscard]] std::int32_t THRESHOLD_SHIFT_PER_MISSING_AMENITY() const { return m_THRESHOLD_SHIFT_PER_MISSING_AMENITY; }
    // Linux XP2 RVA 0x278e9b0
    [[nodiscard]] std::int32_t THRESHOLD_SHIFT_PER_PAST_DARK_AGE() const { return m_THRESHOLD_SHIFT_PER_PAST_DARK_AGE; }
    // Linux XP2 RVA 0x278e9a0
    [[nodiscard]] std::int32_t THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE() const { return m_THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE; }
    // Linux XP2 RVA 0x2869bf0
    [[nodiscard]] bool TOURISM_ADVANCED_ERA_WONDER() const { return m_TOURISM_ADVANCED_ERA_WONDER; }
    // Linux XP2 RVA 0x2869be0
    [[nodiscard]] std::int32_t TOURISM_BASE_FROM_WONDER() const { return m_TOURISM_BASE_FROM_WONDER; }
    // Linux XP2 RVA 0x2bf3c60
    [[nodiscard]] std::int32_t TOURISM_BOMB_WONDER_ADDITIONAL() const { return m_TOURISM_BOMB_WONDER_ADDITIONAL; }
    // Linux XP2 RVA 0x2a81490
    [[nodiscard]] std::int32_t TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER() const { return m_TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER; }
    // Linux XP2 RVA 0x2a81120
    [[nodiscard]] std::int32_t TOURISM_CULTURE_PER_CITIZEN() const { return m_TOURISM_CULTURE_PER_CITIZEN; }
    // Linux XP2 RVA 0x2a81440
    [[nodiscard]] std::int32_t TOURISM_DIFFERENT_RELIGION_REDUCTION() const { return m_TOURISM_DIFFERENT_RELIGION_REDUCTION; }
    // Linux XP2 RVA 0x2882d60
    [[nodiscard]] std::int32_t TOURISM_FROM_HOLY_CITY() const { return m_TOURISM_FROM_HOLY_CITY; }
    // Linux XP2 RVA 0x2a81480
    [[nodiscard]] std::int32_t TOURISM_OPEN_BORDERS_BONUS() const { return m_TOURISM_OPEN_BORDERS_BONUS; }
    // Linux XP2 RVA 0x2a81550
    [[nodiscard]] std::int32_t TOURISM_TOURISM_TO_MOVE_CITIZEN() const { return m_TOURISM_TOURISM_TO_MOVE_CITIZEN; }
    // Linux XP2 RVA 0x2a81470
    [[nodiscard]] std::int32_t TOURISM_TRADE_ROUTE_BONUS() const { return m_TOURISM_TRADE_ROUTE_BONUS; }
    // Linux XP2 RVA 0x2b985a0
    [[nodiscard]] std::int32_t TRADE_ROUTE_BASE_RANGE() const { return m_TRADE_ROUTE_BASE_RANGE; }
    // Linux XP2 RVA 0x2c0d790
    [[nodiscard]] std::int32_t TRADE_ROUTE_GOLD_CULTURAL_DOMINANCE() const { return m_TRADE_ROUTE_GOLD_CULTURAL_DOMINANCE; }
    // Linux XP2 RVA 0x2b985b0
    [[nodiscard]] std::int32_t TRADE_ROUTE_LAND_RANGE_REFUEL() const { return m_TRADE_ROUTE_LAND_RANGE_REFUEL; }
    // Linux XP2 RVA 0x2c10cf0
    [[nodiscard]] bool TRADE_ROUTE_PLACES_ROADS() const { return m_TRADE_ROUTE_PLACES_ROADS; }
    // Linux XP2 RVA 0x2c0d720
    [[nodiscard]] float TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO() const { return m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO; }
    // Linux XP2 RVA 0x2c0d090
    [[nodiscard]] std::int32_t TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE() const { return m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE; }
    // Linux XP2 RVA 0x2c0d070
    [[nodiscard]] std::int32_t TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS() const { return m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS; }
    // Linux XP2 RVA 0x2c0d080
    [[nodiscard]] std::int32_t TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE() const { return m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE; }
    // Linux XP2 RVA 0x2c0d0a0
    [[nodiscard]] std::int32_t TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE() const { return m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE; }
    // Linux XP2 RVA 0x2c0d510
    [[nodiscard]] std::int32_t TRADE_ROUTE_TURN_DURATION_BASE() const { return m_TRADE_ROUTE_TURN_DURATION_BASE; }
    // Linux XP2 RVA 0x2b985c0
    [[nodiscard]] std::int32_t TRADE_ROUTE_WATER_RANGE_REFUEL() const { return m_TRADE_ROUTE_WATER_RANGE_REFUEL; }
    // Linux XP2 RVA 0x2b985e0
    [[nodiscard]] std::int32_t TRADING_POST_GOLD_IN_FOREIGN_CITY() const { return m_TRADING_POST_GOLD_IN_FOREIGN_CITY; }
    // Linux XP2 RVA 0x2b985f0
    [[nodiscard]] std::int32_t TRADING_POST_GOLD_IN_OWN_CITY() const { return m_TRADING_POST_GOLD_IN_OWN_CITY; }
    // Linux XP2 RVA 0x2d12e90
    [[nodiscard]] std::int32_t TUNDRA_FERTILITY_MODIFIER() const { return m_TUNDRA_FERTILITY_MODIFIER; }
    // Linux XP2 RVA 0x27b3a80
    [[nodiscard]] float UNIT_ARMY_COST_MODIFIER() const { return m_UNIT_ARMY_COST_MODIFIER; }
    // Linux XP2 RVA 0x27b3a70
    [[nodiscard]] float UNIT_CORPS_COST_MODIFIER() const { return m_UNIT_CORPS_COST_MODIFIER; }
    // Linux XP2 RVA 0x2d8ce60
    [[nodiscard]] std::int32_t UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME() const { return m_UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME; }
    // Linux XP2 RVA 0x243c550
    [[nodiscard]] std::int32_t UNIT_MAX_DIRECT_LOYALTY_DAMAGE() const { return m_UNIT_MAX_DIRECT_LOYALTY_DAMAGE; }
    // Linux XP2 RVA 0x2bab2e0
    [[nodiscard]] std::int32_t UNIT_MAX_STR_REDUCTION_INSUFFICIENT_RESOURCES() const { return m_UNIT_MAX_STR_REDUCTION_INSUFFICIENT_RESOURCES; }
    // Linux XP2 RVA 0x2baaa50
    [[nodiscard]] bool UNLOCK_EMBARKATION() const { return m_UNLOCK_EMBARKATION; }
    // Linux XP2 RVA 0x2bf5440
    [[nodiscard]] std::int32_t UPGRADE_BASE_COST() const { return m_UPGRADE_BASE_COST; }
    // Linux XP2 RVA 0x2bf5470
    [[nodiscard]] std::int32_t UPGRADE_MINIMUM_COST() const { return m_UPGRADE_MINIMUM_COST; }
    // Linux XP2 RVA 0x2bf5490
    [[nodiscard]] std::int32_t UPGRADE_MINIMUM_COST_LEVY() const { return m_UPGRADE_MINIMUM_COST_LEVY; }
    // Linux XP2 RVA 0x2bf5450
    [[nodiscard]] std::int32_t UPGRADE_NET_PRODUCTION_PERCENT_COST() const { return m_UPGRADE_NET_PRODUCTION_PERCENT_COST; }
    // Linux XP2 RVA 0x208ea30
    [[nodiscard]] std::int32_t WAR_WEARINESS_DECAY_PEACE_DECLARED() const { return m_WAR_WEARINESS_DECAY_PEACE_DECLARED; }
    // Linux XP2 RVA 0x2ab7ae0
    [[nodiscard]] std::int32_t WAR_WEARINESS_DECAY_TURN_AT_PEACE() const { return m_WAR_WEARINESS_DECAY_TURN_AT_PEACE; }
    // Linux XP2 RVA 0x2ab7ad0
    [[nodiscard]] std::int32_t WAR_WEARINESS_DECAY_TURN_AT_WAR() const { return m_WAR_WEARINESS_DECAY_TURN_AT_WAR; }
    // Linux XP2 RVA 0x2ab7b50
    [[nodiscard]] std::int32_t WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_AT_WAR_CITY() const { return m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_AT_WAR_CITY; }
    // Linux XP2 RVA 0x2ab7bf0
    [[nodiscard]] std::int32_t WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_FOUNDED_CITY() const { return m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_FOUNDED_CITY; }
    // Linux XP2 RVA 0x2ab7bb0
    [[nodiscard]] std::int32_t WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY() const { return m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY; }
    // Linux XP2 RVA 0x28e1230
    [[nodiscard]] std::int32_t WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS() const { return m_WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS; }
    // Linux XP2 RVA 0x28e1240
    [[nodiscard]] std::int32_t WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS() const { return m_WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS; }
    // Linux XP2 RVA 0x28e1250
    [[nodiscard]] std::int32_t WAR_WEARINESS_PER_UNIT_KILLED() const { return m_WAR_WEARINESS_PER_UNIT_KILLED; }
    // Linux XP2 RVA 0x28e1260
    [[nodiscard]] std::int32_t WAR_WEARINESS_PER_WMD_LAUNCHED() const { return m_WAR_WEARINESS_PER_WMD_LAUNCHED; }
    // Linux XP2 RVA 0x208ea20
    [[nodiscard]] std::int32_t WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS() const { return m_WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS; }
    // Linux XP2 RVA 0x28e1280
    [[nodiscard]] std::int32_t WAR_WEARINESS_WARMONGER_BASE() const { return m_WAR_WEARINESS_WARMONGER_BASE; }
    // Linux XP2 RVA 0x2ab7470
    [[nodiscard]] std::int32_t WARMONGER_CITY_PERCENT_OF_DOW() const { return m_WARMONGER_CITY_PERCENT_OF_DOW; }
    // Linux XP2 RVA 0x2ab7850
    [[nodiscard]] std::int32_t WARMONGER_FINAL_MAJOR_CITY_MULTIPLIER() const { return m_WARMONGER_FINAL_MAJOR_CITY_MULTIPLIER; }
    // Linux XP2 RVA 0x2ab7810
    [[nodiscard]] std::int32_t WARMONGER_LIBERATE_POINTS() const { return m_WARMONGER_LIBERATE_POINTS; }
    // Linux XP2 RVA 0x2ab7440
    [[nodiscard]] std::int32_t WARMONGER_RAZE_PENALTY_PERCENT() const { return m_WARMONGER_RAZE_PENALTY_PERCENT; }
    // Linux XP2 RVA 0x2ab8ac0
    [[nodiscard]] std::int32_t WARMONGER_REDUCTION_IF_AT_WAR() const { return m_WARMONGER_REDUCTION_IF_AT_WAR; }
    // Linux XP2 RVA 0x2ab8ab0
    [[nodiscard]] std::int32_t WARMONGER_REDUCTION_IF_DENOUNCED() const { return m_WARMONGER_REDUCTION_IF_DENOUNCED; }
    // Linux XP2 RVA 0x2ab7880
    [[nodiscard]] std::int32_t WARMONGER_STOP_OCCUPYING_REFUND_PERCENT() const { return m_WARMONGER_STOP_OCCUPYING_REFUND_PERCENT; }
    // Linux XP2 RVA 0x2860250
    [[nodiscard]] std::int32_t WONDER_FREE_TILES_UPON_COMPLETION() const { return m_WONDER_FREE_TILES_UPON_COMPLETION; }
    // Linux XP2 RVA 0x2ab88c0
    [[nodiscard]] std::int32_t WORLD_CONGRESS_ALLIANCE_FAVOR_PER_TURN() const { return m_WORLD_CONGRESS_ALLIANCE_FAVOR_PER_TURN; }
    // Linux XP2 RVA 0x2a67790
    [[nodiscard]] std::int32_t WORLD_CONGRESS_BASELINE_FAVOR_PER_TURN() const { return m_WORLD_CONGRESS_BASELINE_FAVOR_PER_TURN; }
    // Linux XP2 RVA 0x2c4eff0
    [[nodiscard]] std::int32_t WORLD_CONGRESS_INITIAL_ERA() const { return m_WORLD_CONGRESS_INITIAL_ERA; }
    // Linux XP2 RVA 0x2be2b40
    [[nodiscard]] std::int32_t WORLD_CONGRESS_MAX_TIME_BETWEEN_MEETINGS() const { return m_WORLD_CONGRESS_MAX_TIME_BETWEEN_MEETINGS; }
    // Linux XP2 RVA 0x2be2b50
    [[nodiscard]] std::int32_t WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS() const { return m_WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS; }
    // Linux XP2 RVA 0x2939170
    [[nodiscard]] std::int32_t WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN() const { return m_WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN; }
    // Linux XP2 RVA 0x2939180
    [[nodiscard]] std::int32_t WORLD_CONGRESS_REQUEST_FOR_MILITARY_AID_GRIEVANCES_MIN() const { return m_WORLD_CONGRESS_REQUEST_FOR_MILITARY_AID_GRIEVANCES_MIN; }
    // Linux XP2 RVA 0x2c4f040
    [[nodiscard]] std::int32_t WORLD_CONGRESS_SUZERAIN_FAVOR_PER_TURN() const { return m_WORLD_CONGRESS_SUZERAIN_FAVOR_PER_TURN; }
    // Linux XP2 RVA 0x2b985d0
    [[nodiscard]] std::int32_t WORLD_CONGRESS_TRADE_PARTNER_FAVOR_PER_TURN() const { return m_WORLD_CONGRESS_TRADE_PARTNER_FAVOR_PER_TURN; }
    // Linux XP2 RVA 0x2bf6a70
    [[nodiscard]] std::int32_t YIELD_FOOD_CITY_TERRAIN_REPLACE() const { return m_YIELD_FOOD_CITY_TERRAIN_REPLACE; }
    // Linux XP2 RVA 0x2b14710
    [[nodiscard]] std::int32_t YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM() const { return m_YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM; }
    // Linux XP2 RVA 0x2bf6a80
    [[nodiscard]] std::int32_t YIELD_PRODUCTION_CITY_TERRAIN_REPLACE() const { return m_YIELD_PRODUCTION_CITY_TERRAIN_REPLACE; }

private:
    std::int32_t m_AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS;
    std::int32_t m_AGENDAS_MAJOR_CIV_RANDOM_AGENDAS;
    float m_AI_BASE_LUXURY_VALUE;
    std::int32_t m_AI_CURRENT_TASK_BIAS;
    float m_AI_DISCOUNT_RATE;
    std::int32_t m_AI_ISLAND_COAST_PERCENTAGE;
    std::int32_t m_AI_TRADE_VALUE_FOR_AID;
    std::int32_t m_AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS;
    std::int32_t m_AI_TURNS_BETWEEN_PEACE_OFFERS;
    std::int32_t m_AI_TURNS_BETWEEN_TRADES;
    float m_AI_ZONE_OF_CONTROL_DISCOUNT;
    std::int32_t m_ALLIANCE_LEVEL_COUNT;
    std::int32_t m_ALLIANCE_LEVEL_THREE_XP;
    std::int32_t m_ALLIANCE_LEVEL_TWO_XP;
    std::int32_t m_ALLIANCE_POINTS_FOR_DEAL;
    std::int32_t m_ALLIANCE_POINTS_FOR_SOCIETY;
    std::int32_t m_ALLIANCE_POINTS_FOR_TRADE;
    std::int32_t m_ALLIANCE_POINTS_MULTIPLIER;
    std::int32_t m_ARCHAEOLOGY_MAX_ERA;
    std::int32_t m_ARCHAEOLOGY_SITES_PER_CIV_LAND;
    std::int32_t m_ARCHAEOLOGY_SITES_PER_CIV_SEA;
    float m_AVOID_FEATURE_MAX_MULTIPLIER;
    std::int32_t m_AVOID_FEATURE_MAX_THRESHOLD;
    std::int32_t m_BARBARIAN_BOLDNESS_PER_CAMP_ATTACK;
    std::int32_t m_BARBARIAN_BOLDNESS_PER_KILL;
    std::int32_t m_BARBARIAN_BOLDNESS_PER_SCOUT_LOST;
    std::int32_t m_BARBARIAN_BOLDNESS_PER_TURN;
    std::int32_t m_BARBARIAN_BOLDNESS_PER_UNIT_LOST;
    std::int32_t m_BARBARIAN_CAMP_COASTAL_SPAWN_ROLL;
    std::int32_t m_BARBARIAN_CAMP_EXTRA_DISTANCE_PER_LOW_DIFFICULTY;
    std::int32_t m_BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD;
    std::int32_t m_BARBARIAN_CAMP_MAX_PER_MAJOR_CIV;
    std::int32_t m_BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP;
    std::int32_t m_BARBARIAN_CAMP_MINIMUM_DISTANCE_CITY;
    std::int32_t m_BARBARIAN_CAMP_ODDS_OF_NEW_CAMP_SPAWNING;
    std::int32_t m_BARBARIAN_CLANS_BRIBE_COST_PER_CITY;
    std::int32_t m_BARBARIAN_CLANS_CIV_CONVERSION_INCREMENT_CHANCE;
    std::int32_t m_BARBARIAN_CLANS_CIV_CONVERSION_POINTS_STANDARD;
    float m_BARBARIAN_CLANS_HIRE_COST_SCALAR;
    float m_BARBARIAN_CLANS_RANSOM_COST_SCALAR;
    std::int32_t m_BARBARIAN_CLANS_TECH_STEAL_INTERVAL_STANDARD;
    std::int32_t m_BARBARIAN_CLANS_TECH_STEAL_VARIANCE_STANDARD;
    std::int32_t m_BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD;
    std::int32_t m_BARBARIAN_CLANS_UNIQUE_UNIT_STRENGTH_RANGE;
    std::int32_t m_BARBARIAN_DEFENSE_ALL_UNITS;
    std::int32_t m_BARBARIAN_DEFENSE_RANGED_UNITS;
    std::int32_t m_BARBARIAN_LOWER_THROTTLE_PER_DIFFICULTY;
    std::int32_t m_BARBARIAN_MAX_THROTTLE_PER_RAID;
    std::int32_t m_BARBARIAN_NUM_RANDOM_UNIT_CHOICES;
    std::int32_t m_BARBARIAN_RELEASE_VARIATION;
    std::int32_t m_BARBARIAN_TECH_PERCENT;
    std::int32_t m_BONUS_RESOURCE_FERTILITY;
    std::int32_t m_CAPITAL_IDENTITY_PRESSURE_MAXIMUM;
    std::int32_t m_CAPITAL_IDENTITY_PRESSURE_MINIMUM;
    std::int32_t m_CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MAXIUMUM_BASE;
    std::int32_t m_CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MINIMUM;
    std::int32_t m_CITIZEN_IDENTITY_GREAT_WORK_RADIUS_CUTOFF;
    std::int32_t m_CITIZEN_IDENTITY_PRESSURE_BASE;
    std::int32_t m_CITIZEN_IDENTITY_PRESSURE_CAPITAL;
    std::int32_t m_CITIZEN_IDENTITY_PRESSURE_MOD_CULTURAL_DOMINANCE;
    std::int32_t m_CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF;
    std::int32_t m_CITIZEN_IDENTITY_WONDER_RADIUS_CUTOFF;
    std::int32_t m_CITY_AMENITIES_FOR_FREE;
    std::int32_t m_CITY_CAPTURED_DAMAGE_PERCENTAGE;
    bool m_CITY_CENTER_TRAIN_WHEN_CONTAMINATED;
    std::int32_t m_CITY_FOOD_CONSUMPTION_PER_POPULATION;
    float m_CITY_GROWTH_EXPONENT;
    std::int32_t m_CITY_GROWTH_MULTIPLIER;
    float m_CITY_GROWTH_OCCUPATION_MULTIPLIER;
    std::int32_t m_CITY_GROWTH_THRESHOLD;
    std::int32_t m_CITY_HOUSING_LEFT_25PCT_GROWTH;
    std::int32_t m_CITY_HOUSING_LEFT_50PCT_GROWTH;
    std::int32_t m_CITY_HOUSING_LEFT_ZERO_GROWTH;
    std::int32_t m_CITY_MAX_BUY_PLOT_RANGE;
    std::int32_t m_CITY_MIN_DISTANCE_FOR_INCURSION;
    std::int32_t m_CITY_MIN_RANGE;
    std::int32_t m_CITY_MOVEMENT_COST;
    std::int32_t m_CITY_NORMAL_PLOT_WORKER_CAPACITY;
    std::int32_t m_CITY_POP_PER_AMENITY;
    std::int32_t m_CITY_POPULATION_AQUEDUCT_BOOST;
    std::int32_t m_CITY_POPULATION_AQUEDUCT_MIN;
    std::int32_t m_CITY_POPULATION_COAST;
    float m_CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE;
    std::int32_t m_CITY_POPULATION_NO_WATER;
    std::int32_t m_CITY_POPULATION_RIVER_LAKE;
    std::int32_t m_CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA;
    std::int32_t m_CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA;
    std::int32_t m_CLIMATE_CHANGE_PERCENT_COASTAL_LOWLANDS;
    std::int32_t m_CLIMATE_CO2_PERCENT_FROM_UNITS;
    std::int32_t m_COAST_FERTILITY;
    std::int32_t m_COASTAL_RAID_ADVANCED_MOVEMENT_COST;
    std::int32_t m_COMBAT_AIR_SUPPORT_BONUS_MODIFIER;
    std::int32_t m_COMBAT_AMPHIBIOUS_ATTACK_PENALTY;
    std::int32_t m_COMBAT_ANTI_AIR_SUPPORT_BONUS_MODIFIER;
    std::int32_t m_COMBAT_ARMY_ANTIAIR_STRENGTH_MODIFIER;
    std::int32_t m_COMBAT_ARMY_STRENGTH_MODIFIER;
    std::int32_t m_COMBAT_BASE_CAPTURE_STRENGTH_DIFFERENCE;
    std::int32_t m_COMBAT_BASE_DAMAGE;
    std::int32_t m_COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER;
    bool m_COMBAT_CITIES_OCCUPIED_FOREVER;
    std::int32_t m_COMBAT_CITY_RANGED_DAMAGE_THRESHOLD;
    std::int32_t m_COMBAT_CORPS_ANTIAIR_STRENGTH_MODIFIER;
    std::int32_t m_COMBAT_CORPS_STRENGTH_MODIFIER;
    float m_COMBAT_DAMAGE_MULTIPLIER_MINIMUM;
    std::int32_t m_COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD;
    std::int32_t m_COMBAT_DEFENSE_DAMAGE_PERCENT_MELEE;
    std::int32_t m_COMBAT_DEFENSE_DAMAGE_PERCENT_RANGED;
    std::int32_t m_COMBAT_DISTRICT_STRENGTH_REDUCTION;
    std::int32_t m_COMBAT_FLANKING_BONUS_MODIFIER;
    std::int32_t m_COMBAT_GARRISON_MILITIA_MODIFIER;
    std::int32_t m_COMBAT_HEAL_CITY_GARRISON;
    std::int32_t m_COMBAT_HEAL_CITY_OUTER_DEFENSES;
    std::int32_t m_COMBAT_HEAL_LAND_ENEMY;
    std::int32_t m_COMBAT_HEAL_LAND_FRIENDLY;
    std::int32_t m_COMBAT_HEAL_LAND_NEUTRAL;
    std::int32_t m_COMBAT_HEAL_NAVAL_ENEMY;
    std::int32_t m_COMBAT_HEAL_NAVAL_FRIENDLY;
    std::int32_t m_COMBAT_HEAL_NAVAL_NEUTRAL;
    std::int32_t m_COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN;
    std::int32_t m_COMBAT_HEAL_RELIGIOUS_CHARGE;
    bool m_COMBAT_KEEP_ALL_CITIES_ON_CAPTURE;
    std::int32_t m_COMBAT_MAX_EXTRA_DAMAGE;
    std::int32_t m_COMBAT_MAX_HIT_POINTS;
    std::int32_t m_COMBAT_MAX_NUM_ATTACKS;
    std::int32_t m_COMBAT_MIN_CIVILIAN_DAMAGE_PERCENT;
    std::int32_t m_COMBAT_MIN_HEALTH_PERCENT_TO_ADVANCED_AIR_PILLAGE;
    std::int32_t m_COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE;
    std::int32_t m_COMBAT_MINIMUM_CITY_STRIKE_STRENGTH;
    std::int32_t m_COMBAT_MINIMUM_DAMAGE;
    std::int32_t m_COMBAT_MINIMUM_GARRISON_STRENGTH;
    std::int32_t m_COMBAT_POPULATION_PER_STRENGTH;
    std::int32_t m_COMBAT_POWER_DAMPENER;
    float m_COMBAT_POWER_SCALING;
    std::int32_t m_COMBAT_PUSHBACK_STRENGTH_MODIFIER;
    std::int32_t m_COMBAT_RANGED_VS_DISTRICT_STRENGTH_MODIFIER;
    bool m_COMBAT_RAZE_ANY_CITY;
    std::int32_t m_COMBAT_RELIGIOUS_FOLLOWING_CITY_TILE;
    std::int32_t m_COMBAT_RELIGIOUS_HOLY_CITY_TILE;
    std::int32_t m_COMBAT_RIVER_DEFENSE;
    float m_COMBAT_STRENGTH_FROM_ENVOYS;
    std::int32_t m_COMBAT_STRENGTH_REDUCTION_INSUFFICIENT_FUEL;
    std::int32_t m_COMBAT_SUPPORT_BONUS_MODIFIER;
    std::int32_t m_COMBAT_WOUNDED_DAMAGE_MULTIPLIER;
    std::int32_t m_COMBAT_WOUNDED_DISTRICT_DAMAGE_MULTIPLIER;
    std::int32_t m_COMMEMORATE_BASE_CHOICES_ALLOWED;
    std::int32_t m_COMMEMORATE_OPTIONS_MAX;
    std::int32_t m_CORPORATION_NUM_REQUIRED_RESOURCES;
    std::int32_t m_CULTURE_COST_FIRST_PLOT;
    float m_CULTURE_COST_LATER_PLOT_EXPONENT;
    std::int32_t m_CULTURE_COST_LATER_PLOT_MULTIPLIER;
    std::int32_t m_CULTURE_PERCENTAGE_YIELD_PER_POP;
    std::int32_t m_DARK_AGE_SCORE_BASE_THRESHOLD;
    std::int32_t m_DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED;
    std::int32_t m_DIPLOMACY_ADJACENT_EMPIRE_RANGE;
    std::int32_t m_DIPLOMACY_ALLIANCE_TIME_LIMIT;
    std::int32_t m_DIPLOMACY_DECLARED_FRIENDSHIP_TIME_LIMIT;
    std::int32_t m_DIPLOMACY_DEFENSIVE_PACT_TIME_LIMIT;
    std::int32_t m_DIPLOMACY_DENOUNCE_TIME_LIMIT;
    std::int32_t m_DIPLOMACY_DENOUNCE_WAR_DELAY;
    std::int32_t m_DIPLOMACY_EARLIEST_MAJOR_DOW_TURN;
    std::int32_t m_DIPLOMACY_FIRST_MEET_HOSPITALITY_DISTANCE;
    std::int32_t m_DIPLOMACY_MAXIMUM_LOPSIDED_DEAL_MODIFIER;
    std::int32_t m_DIPLOMACY_PEACE_MIN_TURNS;
    std::int32_t m_DIPLOMACY_RESEARCH_AGREEMENT_BEAKER_PERCENTAGE;
    std::int32_t m_DIPLOMACY_SIGNIFICANTLY_LOPSIDED_DEAL;
    std::int32_t m_DIPLOMACY_VISIBILITY_TO_SEE_THREAT;
    std::int32_t m_DIPLOMACY_VISIBILITY_TO_SEE_TRUST;
    bool m_DIPLOMACY_WAR_LAST_FOREVER;
    std::int32_t m_DIPLOMACY_WAR_MIN_TURNS;
    std::int32_t m_DIPLOMACY_WARMONGER_POINT_PERCENT_DECAY;
    std::int32_t m_DIPLOMATIC_VICTORY_POINTS_REQUIRED;
    std::int32_t m_DISTRICT_POPULATION_REQUIRED_PER;
    std::int32_t m_DROUGHT_FOOD_LOSS_PER_TILE;
    std::int32_t m_EMERGENCY_FAVOR;
    std::int32_t m_EMERGENCY_GOLD_PER_MEMBER_PER_ERA;
    std::int32_t m_ESPIONAGE_BONUS_GAIN_SOURCES;
    std::int32_t m_ESPIONAGE_ESCAPE_BASE_CHANCE;
    std::int32_t m_ESPIONAGE_ESCAPE_COUNTERSPY_LEVEL_MODIFIER;
    std::int32_t m_ESPIONAGE_ESCAPE_LEVEL_BOOST;
    std::int32_t m_ESPIONAGE_ESCAPE_POLICE_CORRECT_MODIFIER;
    std::int32_t m_ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED;
    std::int32_t m_ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED;
    std::int32_t m_ESPIONAGE_FOMENT_UNREST_BASE_IDENTITY_CHANGE;
    std::int32_t m_ESPIONAGE_FOMENT_UNREST_BASE_LOYALTY_CHANGE;
    std::int32_t m_ESPIONAGE_FOMENT_UNREST_LEVEL_IDENTITY_CHANGE;
    std::int32_t m_ESPIONAGE_FOMENT_UNREST_LEVEL_LOYALTY_CHANGE;
    std::int32_t m_ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER;
    std::int32_t m_ESPIONAGE_MAX_LEVEL;
    std::int32_t m_ESPIONAGE_MISSION_LENGTH_REDUCTION_CULTURAL_DOMINANCE;
    std::int32_t m_ESPIONAGE_NEUTRALIZE_GOVERNOR_BASE_TURNS;
    std::int32_t m_EXPERIENCE_ACTIVATE_GOODY_HUT;
    std::int32_t m_EXPERIENCE_BARB_SOFT_CAP;
    std::int32_t m_EXPERIENCE_CITY_CAPTURED;
    std::int32_t m_EXPERIENCE_COMBAT_ATTACKER_BONUS;
    std::int32_t m_EXPERIENCE_COMBAT_RANGED;
    std::int32_t m_EXPERIENCE_DISTRICT_VS_UNIT;
    std::int32_t m_EXPERIENCE_KILL_BONUS;
    std::int32_t m_EXPERIENCE_MAX_BARB_LEVEL;
    std::int32_t m_EXPERIENCE_MAX_LEVEL;
    std::int32_t m_EXPERIENCE_MAXIMUM_ONE_COMBAT;
    std::int32_t m_EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER;
    std::int32_t m_EXPERIENCE_NOT_COMBAT_RANGED;
    std::int32_t m_EXPERIENCE_PROMOTE_HEALED;
    std::int32_t m_EXPERIENCE_RETRAIN_HEALED;
    std::int32_t m_EXPERIENCE_REVEAL_NATURAL_WONDER;
    std::int32_t m_EXPERIENCE_UNIT_VS_DISTRICT_NOT_CITY_CAPTURED;
    float m_FAITH_PER_UNUSED_GREAT_PERSON_POINT;
    std::int32_t m_FAVOR_CO2_DIVISOR;
    std::int32_t m_FAVOR_CO2_MAXIMUM;
    std::int32_t m_FAVOR_CO2_MINIMUM;
    std::int32_t m_FAVOR_COST_FOR_EMERGENCY;
    std::int32_t m_FAVOR_COST_FOR_REQUEST;
    std::int32_t m_FAVOR_FOR_LIBERATE_CITY_STATE;
    std::int32_t m_FAVOR_FOR_LIBERATE_PLAYER_CITY;
    std::int32_t m_FAVOR_FOR_REVIVE_PLAYER;
    std::int32_t m_FAVOR_GRIEVANCES_DIVISOR;
    std::int32_t m_FAVOR_GRIEVANCES_MAXIMUM;
    std::int32_t m_FAVOR_GRIEVANCES_MINIMUM;
    std::int32_t m_FAVOR_GRIEVANCES_START;
    std::int32_t m_FAVOR_PER_OWNED_ORIGINAL_CAPITAL;
    std::int32_t m_FORTIFY_BONUS_PER_TURN;
    std::int32_t m_FORTIFY_TURN_MAX;
    std::int32_t m_FRESH_WATER_FERTILITY;
    std::int32_t m_GAME_COST_ESCALATION;
    std::int32_t m_GOLD_EQUIVALENT_OTHER_YIELDS;
    std::int32_t m_GOLD_INTEREST_MAX_PER_TURN;
    std::int32_t m_GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE;
    std::int32_t m_GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE;
    std::int32_t m_GOLD_NEGATIVE_BALANCE_SUBSEQUENT_AMENITY_LOSS;
    std::int32_t m_GOLD_NEGATIVE_BALANCE_SUBSEQUENT_DISBAND_UNIT;
    std::int32_t m_GOLD_PERCENTAGE_YIELD_PER_UNASSIGNED_POP;
    std::int32_t m_GOLD_PURCHASE_MULTIPLIER;
    std::int32_t m_GOLDEN_AGE_SCORE_BASE_THRESHOLD;
    bool m_GOVERNMENT_ALLOW_EMPTY_POLICY_SLOTS;
    std::int32_t m_GOVERNMENT_BASE_ANARCHY_TURNS;
    bool m_GOVERNMENT_UNLOCK_WITH_FAITH;
    std::int32_t m_GOVERNOR_BASE_TURNS_TO_ESTABLISH;
    std::int32_t m_GREATWORK_ART_LOCK_TIME;
    std::int32_t m_GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE;
    std::int32_t m_GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST;
    std::int32_t m_GRIEVANCES_FOR_DENOUNCEMENT;
    std::int32_t m_GRIEVANCES_HAVE_ENVOYS_CITY_STATE_DOW;
    std::int32_t m_GRIEVANCES_POSSESS_CAPITAL_PER_TURN;
    std::int32_t m_GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN;
    std::int32_t m_GRIEVANCES_SUZERAIN_CITY_STATE_DOW;
    std::int32_t m_HARVEST_IMPROVED_DEGRADATION;
    std::int32_t m_HARVEST_PILLAGED_DEGRADATION;
    std::int32_t m_HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD;
    std::int32_t m_HERO_AI_DISCOVERY_MIN_TURN_STANDARD;
    std::int32_t m_HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD;
    std::int32_t m_HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE;
    std::int32_t m_HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN;
    std::int32_t m_HERO_DISCOVER_CHANCE_GOODY_HUT;
    std::int32_t m_HERO_DISCOVER_CHANCE_NATURAL_WONDER;
    std::int32_t m_HERO_DISCOVER_CHANCE_NEW_CONTINENT;
    std::int32_t m_HERO_LOST_CLAIM_SALVAGE_PERCENT;
    std::int32_t m_HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD;
    std::int32_t m_ICE_TILES_PERCENT;
    std::int32_t m_IDENTITY_PER_TURN_FROM_CITY_STATES;
    std::int32_t m_IDENTITY_PER_TURN_FROM_FREE_CITIES;
    std::int32_t m_IDENTITY_PER_TURN_FROM_HIGHEST_INFLUENCE_TOKENS_PER_TOKEN;
    std::int32_t m_IDENTITY_PER_TURN_FROM_MARTIAL_LAW;
    std::int32_t m_IDENTITY_PER_TURN_FROM_OCCUPATION_MAX;
    std::int32_t m_IDENTITY_PER_TURN_FROM_OCCUPATION_MIN;
    std::int32_t m_IDENTITY_PER_TURN_FROM_OCCUPATION_MULTIPLIER;
    std::int32_t m_IDENTITY_PER_TURN_FROM_ORIGINAL_OWNER_ON_FREE_CITY;
    std::int32_t m_IDENTITY_PER_TURN_FROM_OWNER_BEFORE_OCCUPATION_ON_FREE_CITY;
    std::int32_t m_IDENTITY_PER_TURN_FROM_RELIGION_MATCHING_FOUNDED;
    std::int32_t m_IDENTITY_PER_TURN_FROM_RELIGION_MISMATCHING_FOUNDED;
    std::int32_t m_IDENTITY_PER_TURN_FROM_STARVATION;
    std::int32_t m_INDUSTRY_NUM_REQUIRED_RESOURCES;
    std::int32_t m_INFLUENCE_TOKENS_FREE_FOR_FIRST_PLAYER_MEET;
    std::int32_t m_INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN;
    std::int32_t m_LAKE_MAX_AREA_SIZE;
    std::int32_t m_LAKE_PLOT_RANDOM;
    std::int32_t m_LEVY_MILITARY_PERCENT_OF_UNIT_PURCHASE_COST;
    std::int32_t m_LEVY_MILITARY_TURN_DURATION;
    std::int32_t m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT;
    std::int32_t m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_ORIGINAL_OWNER;
    std::int32_t m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_OWNER_BEFORE_OCCUPATION;
    std::int32_t m_LOYALTY_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY;
    std::int32_t m_LOYALTY_AFTER_TRANSFERRED_BY_LIBERATION;
    std::int32_t m_LOYALTY_FROM_EXCESS_SCORE_DIVISOR;
    float m_LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER;
    std::int32_t m_LOYALTY_MAXIMUM;
    std::int32_t m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY;
    float m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_RATIO;
    std::int32_t m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_LOYALTY;
    float m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_RATIO;
    std::int32_t m_LOYALTY_START;
    std::int32_t m_LUXURY_HAPPINESS_LOSS_PER_ERA;
    std::int32_t m_LUXURY_HAPPINESS_MINIMUM;
    std::int32_t m_LUXURY_RESOURCE_FERTILITY;
    std::int32_t m_MAP_MAX_FLOODPLAIN_SIZE;
    std::int32_t m_MAP_MIN_FLOODPLAIN_SIZE;
    std::int32_t m_MAX_GOVERNOR_APPOINTMENTS;
    float m_MAYHEM_BUILDING_PILLAGED;
    std::int32_t m_MAYHEM_CAPTURE_CIVILIAN;
    float m_MAYHEM_CITY_DEATH;
    float m_MAYHEM_CITY_DEATH_WITH_BARBARIANS;
    std::int32_t m_MAYHEM_DECLARATION_OF_WAR;
    std::int32_t m_MAYHEM_DENOUNCEMENT;
    float m_MAYHEM_DISTRICT_DEATH;
    float m_MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS;
    float m_MAYHEM_DISTRICT_PILLAGED;
    float m_MAYHEM_IMPROVEMENT_PILLAGED;
    float m_MAYHEM_NUCLEAR_LAUNCH;
    std::int32_t m_MAYHEM_PEACE;
    float m_MAYHEM_PLAYER_DESTROYED;
    float m_MAYHEM_UNIT_COMBAT;
    float m_MAYHEM_UNIT_COMBAT_WITH_BARBARIANS;
    float m_MAYHEM_UNIT_DEATH;
    float m_MAYHEM_UNIT_DEATH_WITH_BARBARIANS;
    std::int32_t m_MONOPOLY_GOLD_BASE_AMOUNT;
    std::int32_t m_MONOPOLY_GOLD_FROM_FOREIGN_TRADE;
    std::int32_t m_MONOPOLY_GOLD_MAX_AMOUNT;
    std::int32_t m_MONOPOLY_GOLD_MED_AMOUNT;
    std::int32_t m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE;
    std::int32_t m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MAX;
    std::int32_t m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MED;
    std::int32_t m_MOUNTAIN_ADJACENT_FERTILITY;
    std::int32_t m_MOVEMENT_EMBARK_COST;
    std::int32_t m_MOVEMENT_PORTAL_COST;
    std::int32_t m_MOVEMENT_RIVER_COST;
    std::int32_t m_MOVEMENT_WHILE_EMBARKED_BASE;
    std::int32_t m_NATIONAL_PARK_AMENITIES_OWNING_CITY;
    std::int32_t m_NATIONAL_PARK_GOLD_YIELD_PER_TOURISM;
    std::int32_t m_NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES;
    std::int32_t m_NATURAL_WONDER_ADJACENT_FERTILITY;
    std::int32_t m_NEXT_ERA_TURN_COUNTDOWN;
    std::int32_t m_OCEAN_MIN_WATER_SIZE;
    std::int32_t m_OWNER_IDENTITY_PERCENT_LOST_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY;
    std::int32_t m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_DOMESTIC_CITY;
    std::int32_t m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_FOREIGN_CITY;
    std::int32_t m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_DOMESTIC_CITY;
    std::int32_t m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_FOREIGN_CITY;
    std::int32_t m_OWNERSHIP_IDENTITY_PRESSURE_FROM_POP_COUNT;
    std::int32_t m_OWNERSHIP_IDENTITY_PRESSURE_TILE_RADIUS;
    std::int32_t m_PARADROP_LONG_RANGE;
    std::int32_t m_PARADROP_SHORT_RANGE;
    std::int32_t m_PILLAGE_ADVANCED_MOVEMENT_COST;
    std::int32_t m_PILLAGE_BUILDING_REPAIR_PERCENT;
    std::int32_t m_PILLAGE_MOVEMENT_COST;
    std::int32_t m_PLOT_BUY_BASE_COST;
    std::int32_t m_PLOT_CONTAMINATION_DAMAGE_BASE;
    std::int32_t m_PLOT_INFLUENCE_BASE_MULTIPLIER;
    std::int32_t m_PLOT_INFLUENCE_DISTANCE_DIVISOR;
    std::int32_t m_PLOT_INFLUENCE_DISTANCE_MULTIPLIER;
    std::int32_t m_PLOT_INFLUENCE_IMPROVEMENT_COST;
    std::int32_t m_PLOT_INFLUENCE_MAX_ACQUIRE_DISTANCE;
    std::int32_t m_PLOT_INFLUENCE_NW_COST;
    std::int32_t m_PLOT_INFLUENCE_RESOURCE_COST;
    std::int32_t m_PLOT_INFLUENCE_RING_COST;
    std::int32_t m_PLOT_INFLUENCE_WATER_COST;
    std::int32_t m_PLOT_INFLUENCE_YIELD_POINT_COST;
    std::uint32_t m_PLOT_UNIT_LIMIT;
    std::int32_t m_PLOT_WATER_DAMAGE_BASE;
    std::int32_t m_POLICY_COST_BASE;
    float m_POLICY_COST_EXPONENT;
    std::int32_t m_POLICY_COST_INCREASE_TO_BE_EXPONENTED;
    std::int32_t m_POLICY_COST_VISIBLE_DIVISOR;
    std::int32_t m_POLICY_ENACTED_DISCOUNT;
    bool m_POLICY_REQUIRE_CITIES;
    std::int32_t m_POWER_MAX_PRODUCTION_MODIFIER_PENALTY;
    std::int32_t m_PURCHASE_DIVISOR;
    std::int32_t m_RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST;
    std::int32_t m_RANDOM_EVENT_START_TURN;
    float m_REBELLION_CHANCE_PER_POINT;
    std::int32_t m_REBELLION_COOLDOWN_TURNS;
    std::int32_t m_RELIGION_HEALING_MULTIPLIER;
    std::int32_t m_RELIGION_INITIAL_BELIEFS;
    std::int32_t m_RELIGION_PANTHEON_MIN_FAITH;
    std::int32_t m_RELIGION_SPREAD_ADJACENT_CITY_DISTANCE;
    std::int32_t m_RELIGION_SPREAD_ADJACENT_PER_TURN_PRESSURE;
    std::int32_t m_RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP;
    std::int32_t m_RELIGION_SPREAD_COMBAT_VICTORY;
    std::int32_t m_RELIGION_SPREAD_HOLY_CITY_PRESSURE_MULTIPLIER;
    std::int32_t m_RELIGION_SPREAD_HOLY_CITY_PRESSURE_PER_POP;
    std::int32_t m_RELIGION_SPREAD_HOLY_SITE_PRESSURE_MULTIPLIER;
    std::int32_t m_RELIGION_SPREAD_RANGE_COMBAT_VICTORY;
    std::int32_t m_RELIGION_SPREAD_RANGE_UNIT_CAPTURE;
    std::int32_t m_RELIGION_SPREAD_STRENGTH_MULTIPLIER;
    float m_RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_DESTINATION;
    float m_RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_ORIGIN;
    std::int32_t m_RELIGION_SPREAD_UNIT_CAPTURE;
    std::int32_t m_RIVER_FERTILITY;
    std::int32_t m_RIVER_PLOTS_PER_EDGE;
    std::int32_t m_RIVER_SEA_WATER_RANGE_DEFAULT;
    std::int32_t m_RIVER_SOURCE_MIN_RIVER_RANGE;
    std::int32_t m_RIVER_SOURCE_MIN_SEAWATER_RANGE;
    std::int32_t m_RIVER_SOURCE_RANGE_DEFAULT;
    std::int32_t m_ROCK_BAND_MAX_LEVEL;
    std::int32_t m_ROCK_BAND_MAX_PROMOTIONS;
    std::int32_t m_SCIENCE_PERCENTAGE_YIELD_PER_POP;
    std::int32_t m_SCIENCE_VICTORY_POINTS_REQUIRED;
    std::int32_t m_SHARE_WAR_GRIEVANCES_ALLY;
    std::int32_t m_SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS;
    std::int32_t m_SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT;
    std::int32_t m_SNOW_ICE_FERTILITY;
    std::int32_t m_START_DISTANCE_FERTILITY_EXCLUSION_ZONE;
    std::int32_t m_START_DISTANCE_MAJOR_CIVILIZATION;
    std::int32_t m_START_DISTANCE_MAJOR_NATURAL_WONDER;
    std::int32_t m_START_DISTANCE_MINOR_CIVILIZATION_START;
    std::int32_t m_START_DISTANCE_MINOR_MAJOR_CIVILIZATION;
    std::int32_t m_START_DISTANCE_MINOR_NATURAL_WONDER;
    std::int32_t m_START_DISTANCE_RANGE_MAJOR;
    std::int32_t m_START_DISTANCE_RANGE_MINOR;
    std::int32_t m_START_FERTILITY_WEIGHT_BONUS;
    std::int32_t m_START_FERTILITY_WEIGHT_CONTINENTAL_DIVIDE;
    std::int32_t m_START_FERTILITY_WEIGHT_LUXURY;
    std::int32_t m_START_LEGENDARY_BONUS_QUANTITY;
    std::int32_t m_START_LEGENDARY_LUXURY_QUANTITY;
    std::int32_t m_STRATEGIC_RESOURCE_FERTILITY;
    std::int32_t m_STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_ADDITIONAL;
    std::int32_t m_STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_RANGE;
    std::int32_t m_STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE;
    std::int32_t m_STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT;
    std::int32_t m_STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE;
    std::int32_t m_STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT;
    std::int32_t m_STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_HEALING;
    std::int32_t m_STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING;
    std::int32_t m_TECH_COST_PERCENT_CHANGE_AFTER_GAME_ERA;
    std::int32_t m_TECH_COST_PERCENT_CHANGE_BEFORE_GAME_ERA;
    std::int32_t m_THRESHOLD_SHIFT_PER_ANARCHY;
    std::int32_t m_THRESHOLD_SHIFT_PER_CITY;
    std::int32_t m_THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_CIVIC;
    std::int32_t m_THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_TECH;
    std::int32_t m_THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_CIVIC;
    std::int32_t m_THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_TECH;
    std::int32_t m_THRESHOLD_SHIFT_PER_MISSING_AMENITY;
    std::int32_t m_THRESHOLD_SHIFT_PER_PAST_DARK_AGE;
    std::int32_t m_THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE;
    bool m_TOURISM_ADVANCED_ERA_WONDER;
    std::int32_t m_TOURISM_BASE_FROM_WONDER;
    std::int32_t m_TOURISM_BOMB_WONDER_ADDITIONAL;
    std::int32_t m_TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER;
    std::int32_t m_TOURISM_CULTURE_PER_CITIZEN;
    std::int32_t m_TOURISM_DIFFERENT_RELIGION_REDUCTION;
    std::int32_t m_TOURISM_FROM_HOLY_CITY;
    std::int32_t m_TOURISM_OPEN_BORDERS_BONUS;
    std::int32_t m_TOURISM_TOURISM_TO_MOVE_CITIZEN;
    std::int32_t m_TOURISM_TRADE_ROUTE_BONUS;
    std::int32_t m_TRADE_ROUTE_BASE_RANGE;
    std::int32_t m_TRADE_ROUTE_GOLD_CULTURAL_DOMINANCE;
    std::int32_t m_TRADE_ROUTE_GOLD_PER_DESTINATION_DISTRICT;
    std::int32_t m_TRADE_ROUTE_GOLD_PER_ORIGIN_DISTRICT;
    std::int32_t m_TRADE_ROUTE_LAND_RANGE_REFUEL;
    bool m_TRADE_ROUTE_PLACES_ROADS;
    float m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO;
    std::int32_t m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE;
    std::int32_t m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS;
    std::int32_t m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE;
    std::int32_t m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE;
    std::int32_t m_TRADE_ROUTE_TURN_DURATION_BASE;
    std::int32_t m_TRADE_ROUTE_WATER_RANGE_REFUEL;
    std::int32_t m_TRADING_POST_GOLD_IN_FOREIGN_CITY;
    std::int32_t m_TRADING_POST_GOLD_IN_OWN_CITY;
    std::int32_t m_TUNDRA_FERTILITY_MODIFIER;
    float m_UNIT_ARMY_COST_MODIFIER;
    float m_UNIT_CORPS_COST_MODIFIER;
    std::int32_t m_UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME;
    std::int32_t m_UNIT_MAX_DIRECT_LOYALTY_DAMAGE;
    std::int32_t m_UNIT_MAX_STR_REDUCTION_INSUFFICIENT_RESOURCES;
    bool m_UNLOCK_EMBARKATION;
    std::int32_t m_UPGRADE_BASE_COST;
    std::int32_t m_UPGRADE_MINIMUM_COST;
    std::int32_t m_UPGRADE_MINIMUM_COST_LEVY;
    std::int32_t m_UPGRADE_NET_PRODUCTION_PERCENT_COST;
    bool m_USE_OLD_WORLD_CONGRESS_FLOW;
    std::int32_t m_WAR_WEARINESS_DECAY_PEACE_DECLARED;
    std::int32_t m_WAR_WEARINESS_DECAY_TURN_AT_PEACE;
    std::int32_t m_WAR_WEARINESS_DECAY_TURN_AT_WAR;
    std::int32_t m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_AT_WAR_CITY;
    std::int32_t m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_FOUNDED_CITY;
    std::int32_t m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY;
    std::int32_t m_WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS;
    std::int32_t m_WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS;
    std::int32_t m_WAR_WEARINESS_PER_UNIT_KILLED;
    std::int32_t m_WAR_WEARINESS_PER_WMD_LAUNCHED;
    std::int32_t m_WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS;
    std::int32_t m_WAR_WEARINESS_WARMONGER_BASE;
    std::int32_t m_WARMONGER_CITY_PERCENT_OF_DOW;
    std::int32_t m_WARMONGER_FINAL_MAJOR_CITY_MULTIPLIER;
    std::int32_t m_WARMONGER_FINAL_MINOR_CITY_MULTIPLIER;
    std::int32_t m_WARMONGER_LIBERATE_POINTS;
    std::int32_t m_WARMONGER_RAZE_PENALTY_PERCENT;
    std::int32_t m_WARMONGER_REDUCTION_IF_AT_WAR;
    std::int32_t m_WARMONGER_REDUCTION_IF_DENOUNCED;
    std::int32_t m_WARMONGER_STOP_OCCUPYING_REFUND_PERCENT;
    std::int32_t m_WONDER_FREE_TILES_UPON_COMPLETION;
    std::int32_t m_WORLD_CONGRESS_ALLIANCE_FAVOR_PER_TURN;
    std::int32_t m_WORLD_CONGRESS_BASELINE_FAVOR_PER_TURN;
    std::int32_t m_WORLD_CONGRESS_INITIAL_ERA;
    float m_WORLD_CONGRESS_MAJORITY_LEADER_MINIMUM;
    std::int32_t m_WORLD_CONGRESS_MAX_TIME_BETWEEN_MEETINGS;
    std::int32_t m_WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS;
    float m_WORLD_CONGRESS_NEARLY_TIED_RANGE;
    std::int32_t m_WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN;
    std::int32_t m_WORLD_CONGRESS_REQUEST_FOR_MILITARY_AID_GRIEVANCES_MIN;
    std::int32_t m_WORLD_CONGRESS_SUZERAIN_FAVOR_PER_TURN;
    std::int32_t m_WORLD_CONGRESS_TRADE_PARTNER_FAVOR_PER_TURN;
    std::int32_t m_YIELD_FOOD_CITY_TERRAIN_REPLACE;
    std::int32_t m_YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM;
    std::int32_t m_YIELD_PRODUCTION_CITY_TERRAIN_REPLACE;

public:
    // XP2 declaration 0x1fe4cc0
    int AI_CURRENT_TASK_BIAS() const;
    // XP2 declaration 0x206de20
    int AI_TRADE_VALUE_FOR_AID() const;
    // XP2 declaration 0x208e8e0
    int AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() const;
    // XP2 declaration 0x208ea50
    int AI_TURNS_BETWEEN_PEACE_OFFERS() const;
    // XP2 declaration 0x208ebf0
    int AI_TURNS_BETWEEN_TRADES() const;
    float AI_ZONE_OF_CONTROL_DISCOUNT() const;
    // XP2 declaration 0x2101ba0
    float AI_DISCOUNT_RATE() const;
    // XP2 declaration 0x2127c50
    int AI_ISLAND_COAST_PERCENTAGE() const;
    // XP2 declaration 0x29b0e20
    float GetFloat(Database::IDatabaseQuery1 * pQuery, const char * szName) const;
    // XP2 declaration 0x29b0e80
    bool GetBool(Database::IDatabaseQuery1 * pQuery, const char * szName) const;
    // XP2 declaration 0x29b0ed0
    int GetInt(Database::IDatabaseQuery1 * pQuery, const char * szName) const;
    // XP2 declaration 0x29b0f20
    bool Get(Database::IDatabaseQuery1 * pQuery, const char * szName, GameCore::FixedPoint * pkValue, GameCore::FixedPoint xDefault) const;
};
} // namespace GameCore::Game

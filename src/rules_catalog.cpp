#include "c6/rules_catalog.hpp"

#include <stdexcept>
#include <utility>

#if __has_include(<sqlite3.h>)
#include <sqlite3.h>
#else
// The Linux runtime package exports this public C ABI without the development headers.
extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
const char* sqlite3_errmsg(sqlite3*);
int sqlite3_prepare_v2(sqlite3*, const char*, int, sqlite3_stmt**, const char**);
int sqlite3_finalize(sqlite3_stmt*);
int sqlite3_step(sqlite3_stmt*);
int sqlite3_column_type(sqlite3_stmt*, int);
long long sqlite3_column_int64(sqlite3_stmt*, int);
const unsigned char* sqlite3_column_text(sqlite3_stmt*, int);
int sqlite3_column_bytes(sqlite3_stmt*, int);
}
constexpr int SQLITE_OPEN_READONLY = 1, SQLITE_OPEN_URI = 64;
constexpr int SQLITE_INTEGER = 1, SQLITE_TEXT = 3;
constexpr int SQLITE_OK = 0, SQLITE_ROW = 100, SQLITE_DONE = 101;
#endif

namespace c6::rules {

Catalog::Catalog(const std::filesystem::path& file) {
    // Encode filename delimiters before adding the immutable URI parameter.
    std::string uri = "file:";
    for (const char c : std::filesystem::absolute(file).string()) {
        switch (c) {
        case '\0': throw std::invalid_argument("invalid rules catalog filename");
        case '?': uri += "%3F"; break;
        case '#': uri += "%23"; break;
        case '%': uri += "%25"; break;
        default: uri += c;
        }
    }
    uri += "?immutable=1";
    if (sqlite3_open_v2(uri.c_str(), &db_, SQLITE_OPEN_READONLY | SQLITE_OPEN_URI, nullptr) != SQLITE_OK) {
        const std::runtime_error error(sqlite3_errmsg(db_));
        sqlite3_close(db_);
        throw error;
    }
}

Catalog::~Catalog() { sqlite3_close(db_); }

Query::Query(const Catalog& catalog, const char* sql) : db_(catalog.db_) {
    if (sqlite3_prepare_v2(db_, sql, -1, &statement_, nullptr) != SQLITE_OK || !statement_)
        throw std::runtime_error(sqlite3_errmsg(db_));
}

Query::~Query() { sqlite3_finalize(statement_); }

bool Query::Next() {
    if (done_) return false;
    const auto result = sqlite3_step(statement_);
    if (result == SQLITE_ROW) return true;
    if (result != SQLITE_DONE) throw std::runtime_error(sqlite3_errmsg(db_));
    done_ = true;
    return false;
}

std::int32_t Query::Integer(int column) const {
    if (sqlite3_column_type(statement_, column) != SQLITE_INTEGER)
        throw std::runtime_error("expected integer in rules catalog");
    const auto value = sqlite3_column_int64(statement_, column);
    if (!std::in_range<std::int32_t>(value)) throw std::runtime_error("rules integer out of range");
    return static_cast<std::int32_t>(value);
}

bool Query::Boolean(int column) const {
    const auto value = Integer(column);
    if (value != 0 && value != 1) throw std::runtime_error("expected boolean in rules catalog");
    return value != 0;
}

std::string Query::Text(int column) const {
    if (sqlite3_column_type(statement_, column) != SQLITE_TEXT)
        throw std::runtime_error("expected text in rules catalog");
    const auto* value = reinterpret_cast<const char*>(sqlite3_column_text(statement_, column));
    if (!value) throw std::runtime_error(sqlite3_errmsg(db_));
    std::string text(value, sqlite3_column_bytes(statement_, column));
    if (text.find('\0') != std::string::npos) throw std::runtime_error("embedded null in rules text");
    return text;
}

} // namespace c6::rules

#if 0 // XP2 scaffold
// GameCore::Game::GlobalParameters
// XP2 pending 0x29ad530
GameCore::Game::GlobalParameters::GlobalParameters(Database::IDatabaseConnection1 * pDB) {
    throw "TODO: reconstruct 0x29ad530";
}
// XP2 pending 0x29ad540
void GameCore::Game::GlobalParameters::Initialize(Database::IDatabaseConnection1 * pDB) {
    throw "TODO: reconstruct 0x29ad540";
}
// XP2 pending 0x2b34c90
int GameCore::Game::GlobalParameters::AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS() const {
    throw "TODO: reconstruct 0x2b34c90";
}
// XP2 pending 0x2b34c80
int GameCore::Game::GlobalParameters::AGENDAS_MAJOR_CIV_RANDOM_AGENDAS() const {
    throw "TODO: reconstruct 0x2b34c80";
}
// XP2 pending 0x1fe4cc0
int GameCore::Game::GlobalParameters::AI_CURRENT_TASK_BIAS() const {
    throw "TODO: reconstruct 0x1fe4cc0";
}
// XP2 pending 0x2101ba0
float GameCore::Game::GlobalParameters::AI_DISCOUNT_RATE() const {
    throw "TODO: reconstruct 0x2101ba0";
}
// XP2 pending 0x2127c50
int GameCore::Game::GlobalParameters::AI_ISLAND_COAST_PERCENTAGE() const {
    throw "TODO: reconstruct 0x2127c50";
}
// XP2 pending 0x206de20
int GameCore::Game::GlobalParameters::AI_TRADE_VALUE_FOR_AID() const {
    throw "TODO: reconstruct 0x206de20";
}
// XP2 pending 0x208e8e0
int GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() const {
    throw "TODO: reconstruct 0x208e8e0";
}
// XP2 pending 0x208ea50
int GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_PEACE_OFFERS() const {
    throw "TODO: reconstruct 0x208ea50";
}
// XP2 pending 0x208ebf0
int GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_TRADES() const {
    throw "TODO: reconstruct 0x208ebf0";
}
// XP2 pending 0x20df1a0
float GameCore::Game::GlobalParameters::AI_ZONE_OF_CONTROL_DISCOUNT() const {
    throw "TODO: reconstruct 0x20df1a0";
}
// XP2 pending 0x2747490
int GameCore::Game::GlobalParameters::ALLIANCE_LEVEL_COUNT() const {
    throw "TODO: reconstruct 0x2747490";
}
// XP2 pending 0x27cf1c0
int GameCore::Game::GlobalParameters::ALLIANCE_LEVEL_THREE_XP() const {
    throw "TODO: reconstruct 0x27cf1c0";
}
// XP2 pending 0x27cf1b0
int GameCore::Game::GlobalParameters::ALLIANCE_LEVEL_TWO_XP() const {
    throw "TODO: reconstruct 0x27cf1b0";
}
// XP2 pending 0x29887b0
int GameCore::Game::GlobalParameters::ALLIANCE_POINTS_FOR_SOCIETY() const {
    throw "TODO: reconstruct 0x29887b0";
}
// XP2 pending 0x2988780
int GameCore::Game::GlobalParameters::ALLIANCE_POINTS_FOR_TRADE() const {
    throw "TODO: reconstruct 0x2988780";
}
// XP2 pending 0x2988770
int GameCore::Game::GlobalParameters::ALLIANCE_POINTS_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2988770";
}
// XP2 pending 0x29613f0
int GameCore::Game::GlobalParameters::ARCHAEOLOGY_MAX_ERA() const {
    throw "TODO: reconstruct 0x29613f0";
}
// XP2 pending 0x2961020
int GameCore::Game::GlobalParameters::ARCHAEOLOGY_SITES_PER_CIV_LAND() const {
    throw "TODO: reconstruct 0x2961020";
}
// XP2 pending 0x2961030
int GameCore::Game::GlobalParameters::ARCHAEOLOGY_SITES_PER_CIV_SEA() const {
    throw "TODO: reconstruct 0x2961030";
}
// XP2 pending 0x2d19cd0
float GameCore::Game::GlobalParameters::AVOID_FEATURE_MAX_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2d19cd0";
}
// XP2 pending 0x2d19ce0
int GameCore::Game::GlobalParameters::AVOID_FEATURE_MAX_THRESHOLD() const {
    throw "TODO: reconstruct 0x2d19ce0";
}
// XP2 pending 0x28297a0
int GameCore::Game::GlobalParameters::BARBARIAN_BOLDNESS_PER_KILL() const {
    throw "TODO: reconstruct 0x28297a0";
}
// XP2 pending 0x28297b0
int GameCore::Game::GlobalParameters::BARBARIAN_BOLDNESS_PER_SCOUT_LOST() const {
    throw "TODO: reconstruct 0x28297b0";
}
// XP2 pending 0x2829570
int GameCore::Game::GlobalParameters::BARBARIAN_BOLDNESS_PER_TURN() const {
    throw "TODO: reconstruct 0x2829570";
}
// XP2 pending 0x28297c0
int GameCore::Game::GlobalParameters::BARBARIAN_BOLDNESS_PER_UNIT_LOST() const {
    throw "TODO: reconstruct 0x28297c0";
}
// XP2 pending 0x2832f60
int GameCore::Game::GlobalParameters::BARBARIAN_CAMP_EXTRA_DISTANCE_PER_LOW_DIFFICULTY() const {
    throw "TODO: reconstruct 0x2832f60";
}
// XP2 pending 0x2832d90
int GameCore::Game::GlobalParameters::BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD() const {
    throw "TODO: reconstruct 0x2832d90";
}
// XP2 pending 0x28325b0
int GameCore::Game::GlobalParameters::BARBARIAN_CAMP_MAX_PER_MAJOR_CIV() const {
    throw "TODO: reconstruct 0x28325b0";
}
// XP2 pending 0x2832f30
int GameCore::Game::GlobalParameters::BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP() const {
    throw "TODO: reconstruct 0x2832f30";
}
// XP2 pending 0x2832f50
int GameCore::Game::GlobalParameters::BARBARIAN_CAMP_MINIMUM_DISTANCE_CITY() const {
    throw "TODO: reconstruct 0x2832f50";
}
// XP2 pending 0x263db50
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_BRIBE_COST_PER_CITY() const {
    throw "TODO: reconstruct 0x263db50";
}
// XP2 pending 0x2829490
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_CIV_CONVERSION_INCREMENT_CHANCE() const {
    throw "TODO: reconstruct 0x2829490";
}
// XP2 pending 0x263cda0
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_CIV_CONVERSION_POINTS_STANDARD() const {
    throw "TODO: reconstruct 0x263cda0";
}
// XP2 pending 0x263db40
float GameCore::Game::GlobalParameters::BARBARIAN_CLANS_HIRE_COST_SCALAR() const {
    throw "TODO: reconstruct 0x263db40";
}
// XP2 pending 0x263db60
float GameCore::Game::GlobalParameters::BARBARIAN_CLANS_RANSOM_COST_SCALAR() const {
    throw "TODO: reconstruct 0x263db60";
}
// XP2 pending 0x28294a0
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_TECH_STEAL_INTERVAL_STANDARD() const {
    throw "TODO: reconstruct 0x28294a0";
}
// XP2 pending 0x28294b0
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_TECH_STEAL_VARIANCE_STANDARD() const {
    throw "TODO: reconstruct 0x28294b0";
}
// XP2 pending 0x263cf20
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD() const {
    throw "TODO: reconstruct 0x263cf20";
}
// XP2 pending 0x263d4b0
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_UNIQUE_UNIT_STRENGTH_RANGE() const {
    throw "TODO: reconstruct 0x263d4b0";
}
// XP2 pending 0x21acb50
int GameCore::Game::GlobalParameters::BARBARIAN_DEFENSE_ALL_UNITS() const {
    throw "TODO: reconstruct 0x21acb50";
}
// XP2 pending 0x21acb60
int GameCore::Game::GlobalParameters::BARBARIAN_DEFENSE_RANGED_UNITS() const {
    throw "TODO: reconstruct 0x21acb60";
}
// XP2 pending 0x2832cb0
int GameCore::Game::GlobalParameters::BARBARIAN_LOWER_THROTTLE_PER_DIFFICULTY() const {
    throw "TODO: reconstruct 0x2832cb0";
}
// XP2 pending 0x2832ca0
int GameCore::Game::GlobalParameters::BARBARIAN_MAX_THROTTLE_PER_RAID() const {
    throw "TODO: reconstruct 0x2832ca0";
}
// XP2 pending 0x2832d20
int GameCore::Game::GlobalParameters::BARBARIAN_TECH_PERCENT() const {
    throw "TODO: reconstruct 0x2832d20";
}
// XP2 pending 0x2d12e10
int GameCore::Game::GlobalParameters::BONUS_RESOURCE_FERTILITY() const {
    throw "TODO: reconstruct 0x2d12e10";
}
// XP2 pending 0x28790e0
int GameCore::Game::GlobalParameters::CAPITAL_IDENTITY_PRESSURE_MAXIMUM() const {
    throw "TODO: reconstruct 0x28790e0";
}
// XP2 pending 0x28790f0
int GameCore::Game::GlobalParameters::CAPITAL_IDENTITY_PRESSURE_MINIMUM() const {
    throw "TODO: reconstruct 0x28790f0";
}
// XP2 pending 0x2a6c650
int GameCore::Game::GlobalParameters::CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MAXIUMUM_BASE() const {
    throw "TODO: reconstruct 0x2a6c650";
}
// XP2 pending 0x28790d0
int GameCore::Game::GlobalParameters::CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MINIMUM() const {
    throw "TODO: reconstruct 0x28790d0";
}
// XP2 pending 0x2879970
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_GREAT_WORK_RADIUS_CUTOFF() const {
    throw "TODO: reconstruct 0x2879970";
}
// XP2 pending 0x287ece0
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_PRESSURE_BASE() const {
    throw "TODO: reconstruct 0x287ece0";
}
// XP2 pending 0x2878ff0
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_PRESSURE_CAPITAL() const {
    throw "TODO: reconstruct 0x2878ff0";
}
// XP2 pending 0x28791a0
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_PRESSURE_MOD_CULTURAL_DOMINANCE() const {
    throw "TODO: reconstruct 0x28791a0";
}
// XP2 pending 0x2878f70
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF() const {
    throw "TODO: reconstruct 0x2878f70";
}
// XP2 pending 0x2879e60
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_WONDER_RADIUS_CUTOFF() const {
    throw "TODO: reconstruct 0x2879e60";
}
// XP2 pending 0x2be5810
int GameCore::Game::GlobalParameters::CITY_AMENITIES_FOR_FREE() const {
    throw "TODO: reconstruct 0x2be5810";
}
// XP2 pending 0x28bcf10
int GameCore::Game::GlobalParameters::CITY_CAPTURED_DAMAGE_PERCENTAGE() const {
    throw "TODO: reconstruct 0x28bcf10";
}
// XP2 pending 0x285fa60
bool GameCore::Game::GlobalParameters::CITY_CENTER_TRAIN_WHEN_CONTAMINATED() const {
    throw "TODO: reconstruct 0x285fa60";
}
// XP2 pending 0x2be5850
int GameCore::Game::GlobalParameters::CITY_FOOD_CONSUMPTION_PER_POPULATION() const {
    throw "TODO: reconstruct 0x2be5850";
}
// XP2 pending 0x2be5840
float GameCore::Game::GlobalParameters::CITY_GROWTH_EXPONENT() const {
    throw "TODO: reconstruct 0x2be5840";
}
// XP2 pending 0x2be5830
int GameCore::Game::GlobalParameters::CITY_GROWTH_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2be5830";
}
// XP2 pending 0x288c5c0
float GameCore::Game::GlobalParameters::CITY_GROWTH_OCCUPATION_MULTIPLIER() const {
    throw "TODO: reconstruct 0x288c5c0";
}
// XP2 pending 0x2be5820
int GameCore::Game::GlobalParameters::CITY_GROWTH_THRESHOLD() const {
    throw "TODO: reconstruct 0x2be5820";
}
// XP2 pending 0x2be5870
int GameCore::Game::GlobalParameters::CITY_HOUSING_LEFT_25PCT_GROWTH() const {
    throw "TODO: reconstruct 0x2be5870";
}
// XP2 pending 0x2be5880
int GameCore::Game::GlobalParameters::CITY_HOUSING_LEFT_50PCT_GROWTH() const {
    throw "TODO: reconstruct 0x2be5880";
}
// XP2 pending 0x2be5860
int GameCore::Game::GlobalParameters::CITY_HOUSING_LEFT_ZERO_GROWTH() const {
    throw "TODO: reconstruct 0x2be5860";
}
// XP2 pending 0x2889790
int GameCore::Game::GlobalParameters::CITY_MAX_BUY_PLOT_RANGE() const {
    throw "TODO: reconstruct 0x2889790";
}
// XP2 pending 0x206dfb0
int GameCore::Game::GlobalParameters::CITY_MIN_DISTANCE_FOR_INCURSION() const {
    throw "TODO: reconstruct 0x206dfb0";
}
// XP2 pending 0x212a130
int GameCore::Game::GlobalParameters::CITY_MIN_RANGE() const {
    throw "TODO: reconstruct 0x212a130";
}
// XP2 pending 0x2bcad50
int GameCore::Game::GlobalParameters::CITY_MOVEMENT_COST() const {
    throw "TODO: reconstruct 0x2bcad50";
}
// XP2 pending 0x2871090
int GameCore::Game::GlobalParameters::CITY_NORMAL_PLOT_WORKER_CAPACITY() const {
    throw "TODO: reconstruct 0x2871090";
}
// XP2 pending 0x2be5800
int GameCore::Game::GlobalParameters::CITY_POP_PER_AMENITY() const {
    throw "TODO: reconstruct 0x2be5800";
}
// XP2 pending 0x21d5980
int GameCore::Game::GlobalParameters::CITY_POPULATION_AQUEDUCT_BOOST() const {
    throw "TODO: reconstruct 0x21d5980";
}
// XP2 pending 0x288c6b0
int GameCore::Game::GlobalParameters::CITY_POPULATION_AQUEDUCT_MIN() const {
    throw "TODO: reconstruct 0x288c6b0";
}
// XP2 pending 0x288c6a0
int GameCore::Game::GlobalParameters::CITY_POPULATION_COAST() const {
    throw "TODO: reconstruct 0x288c6a0";
}
// XP2 pending 0x2a5cd20
float GameCore::Game::GlobalParameters::CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE() const {
    throw "TODO: reconstruct 0x2a5cd20";
}
// XP2 pending 0x288c660
int GameCore::Game::GlobalParameters::CITY_POPULATION_NO_WATER() const {
    throw "TODO: reconstruct 0x288c660";
}
// XP2 pending 0x288c690
int GameCore::Game::GlobalParameters::CITY_POPULATION_RIVER_LAKE() const {
    throw "TODO: reconstruct 0x288c690";
}
// XP2 pending 0x297a960
int GameCore::Game::GlobalParameters::CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA() const {
    throw "TODO: reconstruct 0x297a960";
}
// XP2 pending 0x297a970
int GameCore::Game::GlobalParameters::CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA() const {
    throw "TODO: reconstruct 0x297a970";
}
// XP2 pending 0x29744b0
int GameCore::Game::GlobalParameters::CLIMATE_CO2_PERCENT_FROM_UNITS() const {
    throw "TODO: reconstruct 0x29744b0";
}
// XP2 pending 0x2d12e20
int GameCore::Game::GlobalParameters::COAST_FERTILITY() const {
    throw "TODO: reconstruct 0x2d12e20";
}
// XP2 pending 0x2be2570
int GameCore::Game::GlobalParameters::COASTAL_RAID_ADVANCED_MOVEMENT_COST() const {
    throw "TODO: reconstruct 0x2be2570";
}
// XP2 pending 0x2be2380
int GameCore::Game::GlobalParameters::COMBAT_AIR_SUPPORT_BONUS_MODIFIER() const {
    throw "TODO: reconstruct 0x2be2380";
}
// XP2 pending 0x2be23c0
int GameCore::Game::GlobalParameters::COMBAT_AMPHIBIOUS_ATTACK_PENALTY() const {
    throw "TODO: reconstruct 0x2be23c0";
}
// XP2 pending 0x2be2390
int GameCore::Game::GlobalParameters::COMBAT_ANTI_AIR_SUPPORT_BONUS_MODIFIER() const {
    throw "TODO: reconstruct 0x2be2390";
}
// XP2 pending 0x2c2c510
int GameCore::Game::GlobalParameters::COMBAT_ARMY_ANTIAIR_STRENGTH_MODIFIER() const {
    throw "TODO: reconstruct 0x2c2c510";
}
// XP2 pending 0x2004510
int GameCore::Game::GlobalParameters::COMBAT_ARMY_STRENGTH_MODIFIER() const {
    throw "TODO: reconstruct 0x2004510";
}
// XP2 pending 0x2be24b0
int GameCore::Game::GlobalParameters::COMBAT_BASE_CAPTURE_STRENGTH_DIFFERENCE() const {
    throw "TODO: reconstruct 0x2be24b0";
}
// XP2 pending 0x2be2130
int GameCore::Game::GlobalParameters::COMBAT_BASE_DAMAGE() const {
    throw "TODO: reconstruct 0x2be2130";
}
// XP2 pending 0x213ce20
int GameCore::Game::GlobalParameters::COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER() const {
    throw "TODO: reconstruct 0x213ce20";
}
// XP2 pending 0x281a3c0
bool GameCore::Game::GlobalParameters::COMBAT_CITIES_OCCUPIED_FOREVER() const {
    throw "TODO: reconstruct 0x281a3c0";
}
// XP2 pending 0x2c2c500
int GameCore::Game::GlobalParameters::COMBAT_CORPS_ANTIAIR_STRENGTH_MODIFIER() const {
    throw "TODO: reconstruct 0x2c2c500";
}
// XP2 pending 0x2004500
int GameCore::Game::GlobalParameters::COMBAT_CORPS_STRENGTH_MODIFIER() const {
    throw "TODO: reconstruct 0x2004500";
}
// XP2 pending 0x2be2190
int GameCore::Game::GlobalParameters::COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD() const {
    throw "TODO: reconstruct 0x2be2190";
}
// XP2 pending 0x2be21a0
int GameCore::Game::GlobalParameters::COMBAT_DEFENSE_DAMAGE_PERCENT_MELEE() const {
    throw "TODO: reconstruct 0x2be21a0";
}
// XP2 pending 0x2be21b0
int GameCore::Game::GlobalParameters::COMBAT_DEFENSE_DAMAGE_PERCENT_RANGED() const {
    throw "TODO: reconstruct 0x2be21b0";
}
// XP2 pending 0x2be2340
int GameCore::Game::GlobalParameters::COMBAT_FLANKING_BONUS_MODIFIER() const {
    throw "TODO: reconstruct 0x2be2340";
}
// XP2 pending 0x2921a60
int GameCore::Game::GlobalParameters::COMBAT_GARRISON_MILITIA_MODIFIER() const {
    throw "TODO: reconstruct 0x2921a60";
}
// XP2 pending 0x2167850
int GameCore::Game::GlobalParameters::COMBAT_HEAL_CITY_GARRISON() const {
    throw "TODO: reconstruct 0x2167850";
}
// XP2 pending 0x285f850
int GameCore::Game::GlobalParameters::COMBAT_HEAL_CITY_OUTER_DEFENSES() const {
    throw "TODO: reconstruct 0x285f850";
}
// XP2 pending 0x2bf5690
int GameCore::Game::GlobalParameters::COMBAT_HEAL_LAND_ENEMY() const {
    throw "TODO: reconstruct 0x2bf5690";
}
// XP2 pending 0x2bf5680
int GameCore::Game::GlobalParameters::COMBAT_HEAL_LAND_FRIENDLY() const {
    throw "TODO: reconstruct 0x2bf5680";
}
// XP2 pending 0x2bf56a0
int GameCore::Game::GlobalParameters::COMBAT_HEAL_LAND_NEUTRAL() const {
    throw "TODO: reconstruct 0x2bf56a0";
}
// XP2 pending 0x2bf55e0
int GameCore::Game::GlobalParameters::COMBAT_HEAL_NAVAL_ENEMY() const {
    throw "TODO: reconstruct 0x2bf55e0";
}
// XP2 pending 0x2bf55c0
int GameCore::Game::GlobalParameters::COMBAT_HEAL_NAVAL_FRIENDLY() const {
    throw "TODO: reconstruct 0x2bf55c0";
}
// XP2 pending 0x2bf5600
int GameCore::Game::GlobalParameters::COMBAT_HEAL_NAVAL_NEUTRAL() const {
    throw "TODO: reconstruct 0x2bf5600";
}
// XP2 pending 0x285fc70
int GameCore::Game::GlobalParameters::COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN() const {
    throw "TODO: reconstruct 0x285fc70";
}
// XP2 pending 0x2da8aa0
int GameCore::Game::GlobalParameters::COMBAT_HEAL_RELIGIOUS_CHARGE() const {
    throw "TODO: reconstruct 0x2da8aa0";
}
// XP2 pending 0x28e1170
bool GameCore::Game::GlobalParameters::COMBAT_KEEP_ALL_CITIES_ON_CAPTURE() const {
    throw "TODO: reconstruct 0x28e1170";
}
// XP2 pending 0x2be20d0
int GameCore::Game::GlobalParameters::COMBAT_MAX_EXTRA_DAMAGE() const {
    throw "TODO: reconstruct 0x2be20d0";
}
// XP2 pending 0x21c1170
int GameCore::Game::GlobalParameters::COMBAT_MAX_HIT_POINTS() const {
    throw "TODO: reconstruct 0x21c1170";
}
// XP2 pending 0x2c2c480
int GameCore::Game::GlobalParameters::COMBAT_MAX_NUM_ATTACKS() const {
    throw "TODO: reconstruct 0x2c2c480";
}
// XP2 pending 0x2be2150
int GameCore::Game::GlobalParameters::COMBAT_MIN_CIVILIAN_DAMAGE_PERCENT() const {
    throw "TODO: reconstruct 0x2be2150";
}
// XP2 pending 0x2be2490
int GameCore::Game::GlobalParameters::COMBAT_MIN_HEALTH_PERCENT_TO_ADVANCED_AIR_PILLAGE() const {
    throw "TODO: reconstruct 0x2be2490";
}
// XP2 pending 0x2be24a0
int GameCore::Game::GlobalParameters::COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE() const {
    throw "TODO: reconstruct 0x2be24a0";
}
// XP2 pending 0x2b85400
int GameCore::Game::GlobalParameters::COMBAT_MINIMUM_CITY_STRIKE_STRENGTH() const {
    throw "TODO: reconstruct 0x2b85400";
}
// XP2 pending 0x2be2120
int GameCore::Game::GlobalParameters::COMBAT_MINIMUM_DAMAGE() const {
    throw "TODO: reconstruct 0x2be2120";
}
// XP2 pending 0x2be23b0
int GameCore::Game::GlobalParameters::COMBAT_POPULATION_PER_STRENGTH() const {
    throw "TODO: reconstruct 0x2be23b0";
}
// XP2 pending 0x2be2140
int GameCore::Game::GlobalParameters::COMBAT_POWER_DAMPENER() const {
    throw "TODO: reconstruct 0x2be2140";
}
// XP2 pending 0x20dec00
float GameCore::Game::GlobalParameters::COMBAT_POWER_SCALING() const {
    throw "TODO: reconstruct 0x20dec00";
}
// XP2 pending 0x28e1310
int GameCore::Game::GlobalParameters::COMBAT_PUSHBACK_STRENGTH_MODIFIER() const {
    throw "TODO: reconstruct 0x28e1310";
}
// XP2 pending 0x2be2450
int GameCore::Game::GlobalParameters::COMBAT_RANGED_VS_DISTRICT_STRENGTH_MODIFIER() const {
    throw "TODO: reconstruct 0x2be2450";
}
// XP2 pending 0x2bf1e90
bool GameCore::Game::GlobalParameters::COMBAT_RAZE_ANY_CITY() const {
    throw "TODO: reconstruct 0x2bf1e90";
}
// XP2 pending 0x2be2300
int GameCore::Game::GlobalParameters::COMBAT_RELIGIOUS_FOLLOWING_CITY_TILE() const {
    throw "TODO: reconstruct 0x2be2300";
}
// XP2 pending 0x2be2310
int GameCore::Game::GlobalParameters::COMBAT_RELIGIOUS_HOLY_CITY_TILE() const {
    throw "TODO: reconstruct 0x2be2310";
}
// XP2 pending 0x2be22f0
int GameCore::Game::GlobalParameters::COMBAT_RIVER_DEFENSE() const {
    throw "TODO: reconstruct 0x2be22f0";
}
// XP2 pending 0x2921a90
float GameCore::Game::GlobalParameters::COMBAT_STRENGTH_FROM_ENVOYS() const {
    throw "TODO: reconstruct 0x2921a90";
}
// XP2 pending 0x2be2360
int GameCore::Game::GlobalParameters::COMBAT_SUPPORT_BONUS_MODIFIER() const {
    throw "TODO: reconstruct 0x2be2360";
}
// XP2 pending 0x20044f0
int GameCore::Game::GlobalParameters::COMBAT_WOUNDED_DAMAGE_MULTIPLIER() const {
    throw "TODO: reconstruct 0x20044f0";
}
// XP2 pending 0x2be2460
int GameCore::Game::GlobalParameters::COMBAT_WOUNDED_DISTRICT_DAMAGE_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2be2460";
}
// XP2 pending 0x299ded0
int GameCore::Game::GlobalParameters::COMMEMORATE_BASE_CHOICES_ALLOWED() const {
    throw "TODO: reconstruct 0x299ded0";
}
// XP2 pending 0x299e3b0
int GameCore::Game::GlobalParameters::COMMEMORATE_OPTIONS_MAX() const {
    throw "TODO: reconstruct 0x299e3b0";
}
// XP2 pending 0x264caf0
int GameCore::Game::GlobalParameters::CORPORATION_NUM_REQUIRED_RESOURCES() const {
    throw "TODO: reconstruct 0x264caf0";
}
// XP2 pending 0x2883080
int GameCore::Game::GlobalParameters::CULTURE_COST_FIRST_PLOT() const {
    throw "TODO: reconstruct 0x2883080";
}
// XP2 pending 0x2883090
float GameCore::Game::GlobalParameters::CULTURE_COST_LATER_PLOT_EXPONENT() const {
    throw "TODO: reconstruct 0x2883090";
}
// XP2 pending 0x28830a0
int GameCore::Game::GlobalParameters::CULTURE_COST_LATER_PLOT_MULTIPLIER() const {
    throw "TODO: reconstruct 0x28830a0";
}
// XP2 pending 0x289c460
int GameCore::Game::GlobalParameters::CULTURE_PERCENTAGE_YIELD_PER_POP() const {
    throw "TODO: reconstruct 0x289c460";
}
// XP2 pending 0x299d830
int GameCore::Game::GlobalParameters::DARK_AGE_SCORE_BASE_THRESHOLD() const {
    throw "TODO: reconstruct 0x299d830";
}
// XP2 pending 0x242d280
int GameCore::Game::GlobalParameters::DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED() const {
    throw "TODO: reconstruct 0x242d280";
}
// XP2 pending 0x242d270
int GameCore::Game::GlobalParameters::DIPLOMACY_ADJACENT_EMPIRE_RANGE() const {
    throw "TODO: reconstruct 0x242d270";
}
// XP2 pending 0x206dea0
int GameCore::Game::GlobalParameters::DIPLOMACY_ALLIANCE_TIME_LIMIT() const {
    throw "TODO: reconstruct 0x206dea0";
}
// XP2 pending 0x29880f0
int GameCore::Game::GlobalParameters::DIPLOMACY_DECLARED_FRIENDSHIP_TIME_LIMIT() const {
    throw "TODO: reconstruct 0x29880f0";
}
// XP2 pending 0x27474e0
int GameCore::Game::GlobalParameters::DIPLOMACY_DENOUNCE_TIME_LIMIT() const {
    throw "TODO: reconstruct 0x27474e0";
}
// XP2 pending 0x2ab6d80
int GameCore::Game::GlobalParameters::DIPLOMACY_DENOUNCE_WAR_DELAY() const {
    throw "TODO: reconstruct 0x2ab6d80";
}
// XP2 pending 0x2ab6d70
int GameCore::Game::GlobalParameters::DIPLOMACY_EARLIEST_MAJOR_DOW_TURN() const {
    throw "TODO: reconstruct 0x2ab6d70";
}
// XP2 pending 0x2b536e0
int GameCore::Game::GlobalParameters::DIPLOMACY_FIRST_MEET_HOSPITALITY_DISTANCE() const {
    throw "TODO: reconstruct 0x2b536e0";
}
// XP2 pending 0x2adcd80
int GameCore::Game::GlobalParameters::DIPLOMACY_MAXIMUM_LOPSIDED_DEAL_MODIFIER() const {
    throw "TODO: reconstruct 0x2adcd80";
}
// XP2 pending 0x27474d0
int GameCore::Game::GlobalParameters::DIPLOMACY_PEACE_MIN_TURNS() const {
    throw "TODO: reconstruct 0x27474d0";
}
// XP2 pending 0x2ab7350
int GameCore::Game::GlobalParameters::DIPLOMACY_RESEARCH_AGREEMENT_BEAKER_PERCENTAGE() const {
    throw "TODO: reconstruct 0x2ab7350";
}
// XP2 pending 0x2c76230
int GameCore::Game::GlobalParameters::DIPLOMACY_SIGNIFICANTLY_LOPSIDED_DEAL() const {
    throw "TODO: reconstruct 0x2c76230";
}
// XP2 pending 0x206e1f0
int GameCore::Game::GlobalParameters::DIPLOMACY_VISIBILITY_TO_SEE_THREAT() const {
    throw "TODO: reconstruct 0x206e1f0";
}
// XP2 pending 0x206e210
int GameCore::Game::GlobalParameters::DIPLOMACY_VISIBILITY_TO_SEE_TRUST() const {
    throw "TODO: reconstruct 0x206e210";
}
// XP2 pending 0x2ab6de0
bool GameCore::Game::GlobalParameters::DIPLOMACY_WAR_LAST_FOREVER() const {
    throw "TODO: reconstruct 0x2ab6de0";
}
// XP2 pending 0x2ab6df0
int GameCore::Game::GlobalParameters::DIPLOMACY_WAR_MIN_TURNS() const {
    throw "TODO: reconstruct 0x2ab6df0";
}
// XP2 pending 0x285fce0
int GameCore::Game::GlobalParameters::DISTRICT_POPULATION_REQUIRED_PER() const {
    throw "TODO: reconstruct 0x285fce0";
}
// XP2 pending 0x2bf6b90
int GameCore::Game::GlobalParameters::DROUGHT_FOOD_LOSS_PER_TILE() const {
    throw "TODO: reconstruct 0x2bf6b90";
}
// XP2 pending 0x2be5c50
int GameCore::Game::GlobalParameters::EMERGENCY_FAVOR() const {
    throw "TODO: reconstruct 0x2be5c50";
}
// XP2 pending 0x2be5c40
int GameCore::Game::GlobalParameters::EMERGENCY_GOLD_PER_MEMBER_PER_ERA() const {
    throw "TODO: reconstruct 0x2be5c40";
}
// XP2 pending 0x2bea370
int GameCore::Game::GlobalParameters::ESPIONAGE_BONUS_GAIN_SOURCES() const {
    throw "TODO: reconstruct 0x2bea370";
}
// XP2 pending 0x2af4df0
int GameCore::Game::GlobalParameters::ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2af4df0";
}
// XP2 pending 0x2bea340
int GameCore::Game::GlobalParameters::ESPIONAGE_MAX_LEVEL() const {
    throw "TODO: reconstruct 0x2bea340";
}
// XP2 pending 0x2bea150
int GameCore::Game::GlobalParameters::ESPIONAGE_MISSION_LENGTH_REDUCTION_CULTURAL_DOMINANCE() const {
    throw "TODO: reconstruct 0x2bea150";
}
// XP2 pending 0x2b07d30
int GameCore::Game::GlobalParameters::EXPERIENCE_ACTIVATE_GOODY_HUT() const {
    throw "TODO: reconstruct 0x2b07d30";
}
// XP2 pending 0x2be21e0
int GameCore::Game::GlobalParameters::EXPERIENCE_BARB_SOFT_CAP() const {
    throw "TODO: reconstruct 0x2be21e0";
}
// XP2 pending 0x2be2200
int GameCore::Game::GlobalParameters::EXPERIENCE_CITY_CAPTURED() const {
    throw "TODO: reconstruct 0x2be2200";
}
// XP2 pending 0x2be2250
int GameCore::Game::GlobalParameters::EXPERIENCE_COMBAT_ATTACKER_BONUS() const {
    throw "TODO: reconstruct 0x2be2250";
}
// XP2 pending 0x2be2240
int GameCore::Game::GlobalParameters::EXPERIENCE_COMBAT_RANGED() const {
    throw "TODO: reconstruct 0x2be2240";
}
// XP2 pending 0x2be21f0
int GameCore::Game::GlobalParameters::EXPERIENCE_DISTRICT_VS_UNIT() const {
    throw "TODO: reconstruct 0x2be21f0";
}
// XP2 pending 0x2be2230
int GameCore::Game::GlobalParameters::EXPERIENCE_KILL_BONUS() const {
    throw "TODO: reconstruct 0x2be2230";
}
// XP2 pending 0x2be21d0
int GameCore::Game::GlobalParameters::EXPERIENCE_MAX_BARB_LEVEL() const {
    throw "TODO: reconstruct 0x2be21d0";
}
// XP2 pending 0x2be2260
int GameCore::Game::GlobalParameters::EXPERIENCE_MAXIMUM_ONE_COMBAT() const {
    throw "TODO: reconstruct 0x2be2260";
}
// XP2 pending 0x2c19280
int GameCore::Game::GlobalParameters::EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2c19280";
}
// XP2 pending 0x2be2220
int GameCore::Game::GlobalParameters::EXPERIENCE_NOT_COMBAT_RANGED() const {
    throw "TODO: reconstruct 0x2be2220";
}
// XP2 pending 0x21d6330
int GameCore::Game::GlobalParameters::EXPERIENCE_PROMOTE_HEALED() const {
    throw "TODO: reconstruct 0x21d6330";
}
// XP2 pending 0x2c48080
int GameCore::Game::GlobalParameters::EXPERIENCE_REVEAL_NATURAL_WONDER() const {
    throw "TODO: reconstruct 0x2c48080";
}
// XP2 pending 0x2be2210
int GameCore::Game::GlobalParameters::EXPERIENCE_UNIT_VS_DISTRICT_NOT_CITY_CAPTURED() const {
    throw "TODO: reconstruct 0x2be2210";
}
// XP2 pending 0x2b14700
float GameCore::Game::GlobalParameters::FAITH_PER_UNUSED_GREAT_PERSON_POINT() const {
    throw "TODO: reconstruct 0x2b14700";
}
// XP2 pending 0x2c4f090
int GameCore::Game::GlobalParameters::FAVOR_CO2_DIVISOR() const {
    throw "TODO: reconstruct 0x2c4f090";
}
// XP2 pending 0x2c4f0b0
int GameCore::Game::GlobalParameters::FAVOR_CO2_MAXIMUM() const {
    throw "TODO: reconstruct 0x2c4f0b0";
}
// XP2 pending 0x2c4f0a0
int GameCore::Game::GlobalParameters::FAVOR_CO2_MINIMUM() const {
    throw "TODO: reconstruct 0x2c4f0a0";
}
// XP2 pending 0x203b5c0
int GameCore::Game::GlobalParameters::FAVOR_COST_FOR_EMERGENCY() const {
    throw "TODO: reconstruct 0x203b5c0";
}
// XP2 pending 0x2ab7800
int GameCore::Game::GlobalParameters::FAVOR_FOR_LIBERATE_CITY_STATE() const {
    throw "TODO: reconstruct 0x2ab7800";
}
// XP2 pending 0x2ab77b0
int GameCore::Game::GlobalParameters::FAVOR_FOR_LIBERATE_PLAYER_CITY() const {
    throw "TODO: reconstruct 0x2ab77b0";
}
// XP2 pending 0x2ab77c0
int GameCore::Game::GlobalParameters::FAVOR_FOR_REVIVE_PLAYER() const {
    throw "TODO: reconstruct 0x2ab77c0";
}
// XP2 pending 0x2c4f060
int GameCore::Game::GlobalParameters::FAVOR_GRIEVANCES_DIVISOR() const {
    throw "TODO: reconstruct 0x2c4f060";
}
// XP2 pending 0x2c4f080
int GameCore::Game::GlobalParameters::FAVOR_GRIEVANCES_MAXIMUM() const {
    throw "TODO: reconstruct 0x2c4f080";
}
// XP2 pending 0x2c4f070
int GameCore::Game::GlobalParameters::FAVOR_GRIEVANCES_MINIMUM() const {
    throw "TODO: reconstruct 0x2c4f070";
}
// XP2 pending 0x2c4f050
int GameCore::Game::GlobalParameters::FAVOR_GRIEVANCES_START() const {
    throw "TODO: reconstruct 0x2c4f050";
}
// XP2 pending 0x2c4f0c0
int GameCore::Game::GlobalParameters::FAVOR_PER_OWNED_ORIGINAL_CAPITAL() const {
    throw "TODO: reconstruct 0x2c4f0c0";
}
// XP2 pending 0x2be2320
int GameCore::Game::GlobalParameters::FORTIFY_BONUS_PER_TURN() const {
    throw "TODO: reconstruct 0x2be2320";
}
// XP2 pending 0x2c1c170
int GameCore::Game::GlobalParameters::FORTIFY_TURN_MAX() const {
    throw "TODO: reconstruct 0x2c1c170";
}
// XP2 pending 0x2d12e30
int GameCore::Game::GlobalParameters::FRESH_WATER_FERTILITY() const {
    throw "TODO: reconstruct 0x2d12e30";
}
// XP2 pending 0x21d67d0
int GameCore::Game::GlobalParameters::GAME_COST_ESCALATION() const {
    throw "TODO: reconstruct 0x21d67d0";
}
// XP2 pending 0x2a81330
int GameCore::Game::GlobalParameters::GOLD_EQUIVALENT_OTHER_YIELDS() const {
    throw "TODO: reconstruct 0x2a81330";
}
// XP2 pending 0x2b9c980
int GameCore::Game::GlobalParameters::GOLD_INTEREST_MAX_PER_TURN() const {
    throw "TODO: reconstruct 0x2b9c980";
}
// XP2 pending 0x2b9ca20
int GameCore::Game::GlobalParameters::GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE() const {
    throw "TODO: reconstruct 0x2b9ca20";
}
// XP2 pending 0x2b9ca40
int GameCore::Game::GlobalParameters::GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE() const {
    throw "TODO: reconstruct 0x2b9ca40";
}
// XP2 pending 0x2b9ca30
int GameCore::Game::GlobalParameters::GOLD_NEGATIVE_BALANCE_SUBSEQUENT_AMENITY_LOSS() const {
    throw "TODO: reconstruct 0x2b9ca30";
}
// XP2 pending 0x2b9ca50
int GameCore::Game::GlobalParameters::GOLD_NEGATIVE_BALANCE_SUBSEQUENT_DISBAND_UNIT() const {
    throw "TODO: reconstruct 0x2b9ca50";
}
// XP2 pending 0x289c480
int GameCore::Game::GlobalParameters::GOLD_PERCENTAGE_YIELD_PER_UNASSIGNED_POP() const {
    throw "TODO: reconstruct 0x289c480";
}
// XP2 pending 0x2be5950
int GameCore::Game::GlobalParameters::GOLD_PURCHASE_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2be5950";
}
// XP2 pending 0x299d820
int GameCore::Game::GlobalParameters::GOLDEN_AGE_SCORE_BASE_THRESHOLD() const {
    throw "TODO: reconstruct 0x299d820";
}
// XP2 pending 0x2a80f90
int GameCore::Game::GlobalParameters::GOVERNMENT_BASE_ANARCHY_TURNS() const {
    throw "TODO: reconstruct 0x2a80f90";
}
// XP2 pending 0x2b0db20
int GameCore::Game::GlobalParameters::GOVERNOR_BASE_TURNS_TO_ESTABLISH() const {
    throw "TODO: reconstruct 0x2b0db20";
}
// XP2 pending 0x2ab88e0
int GameCore::Game::GlobalParameters::GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE() const {
    throw "TODO: reconstruct 0x2ab88e0";
}
// XP2 pending 0x2ab7430
int GameCore::Game::GlobalParameters::GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST() const {
    throw "TODO: reconstruct 0x2ab7430";
}
// XP2 pending 0x2ab7340
int GameCore::Game::GlobalParameters::GRIEVANCES_FOR_DENOUNCEMENT() const {
    throw "TODO: reconstruct 0x2ab7340";
}
// XP2 pending 0x2ab77a0
int GameCore::Game::GlobalParameters::GRIEVANCES_HAVE_ENVOYS_CITY_STATE_DOW() const {
    throw "TODO: reconstruct 0x2ab77a0";
}
// XP2 pending 0x29889f0
int GameCore::Game::GlobalParameters::GRIEVANCES_POSSESS_CAPITAL_PER_TURN() const {
    throw "TODO: reconstruct 0x29889f0";
}
// XP2 pending 0x2988a00
int GameCore::Game::GlobalParameters::GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN() const {
    throw "TODO: reconstruct 0x2988a00";
}
// XP2 pending 0x2ab7790
int GameCore::Game::GlobalParameters::GRIEVANCES_SUZERAIN_CITY_STATE_DOW() const {
    throw "TODO: reconstruct 0x2ab7790";
}
// XP2 pending 0x2be5960
int GameCore::Game::GlobalParameters::HARVEST_IMPROVED_DEGRADATION() const {
    throw "TODO: reconstruct 0x2be5960";
}
// XP2 pending 0x2be5970
int GameCore::Game::GlobalParameters::HARVEST_PILLAGED_DEGRADATION() const {
    throw "TODO: reconstruct 0x2be5970";
}
// XP2 pending 0x269eeb0
int GameCore::Game::GlobalParameters::HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD() const {
    throw "TODO: reconstruct 0x269eeb0";
}
// XP2 pending 0x269ede0
int GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_MIN_TURN_STANDARD() const {
    throw "TODO: reconstruct 0x269ede0";
}
// XP2 pending 0x269edf0
int GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD() const {
    throw "TODO: reconstruct 0x269edf0";
}
// XP2 pending 0x269ee20
int GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE() const {
    throw "TODO: reconstruct 0x269ee20";
}
// XP2 pending 0x269ee10
int GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN() const {
    throw "TODO: reconstruct 0x269ee10";
}
// XP2 pending 0x269ee00
int GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_GOODY_HUT() const {
    throw "TODO: reconstruct 0x269ee00";
}
// XP2 pending 0x269ee40
int GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_NATURAL_WONDER() const {
    throw "TODO: reconstruct 0x269ee40";
}
// XP2 pending 0x269ee30
int GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_NEW_CONTINENT() const {
    throw "TODO: reconstruct 0x269ee30";
}
// XP2 pending 0x265b150
int GameCore::Game::GlobalParameters::HERO_LOST_CLAIM_SALVAGE_PERCENT() const {
    throw "TODO: reconstruct 0x265b150";
}
// XP2 pending 0x265a600
int GameCore::Game::GlobalParameters::HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD() const {
    throw "TODO: reconstruct 0x265a600";
}
// XP2 pending 0x28790c0
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_CITY_STATES() const {
    throw "TODO: reconstruct 0x28790c0";
}
// XP2 pending 0x28790b0
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_FREE_CITIES() const {
    throw "TODO: reconstruct 0x28790b0";
}
// XP2 pending 0x2879080
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_HIGHEST_INFLUENCE_TOKENS_PER_TOKEN() const {
    throw "TODO: reconstruct 0x2879080";
}
// XP2 pending 0x2879000
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_MARTIAL_LAW() const {
    throw "TODO: reconstruct 0x2879000";
}
// XP2 pending 0x2879040
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_OCCUPATION_MAX() const {
    throw "TODO: reconstruct 0x2879040";
}
// XP2 pending 0x2879030
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_OCCUPATION_MIN() const {
    throw "TODO: reconstruct 0x2879030";
}
// XP2 pending 0x2879020
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_OCCUPATION_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2879020";
}
// XP2 pending 0x2879090
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_ORIGINAL_OWNER_ON_FREE_CITY() const {
    throw "TODO: reconstruct 0x2879090";
}
// XP2 pending 0x28790a0
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_OWNER_BEFORE_OCCUPATION_ON_FREE_CITY() const {
    throw "TODO: reconstruct 0x28790a0";
}
// XP2 pending 0x2879060
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_RELIGION_MATCHING_FOUNDED() const {
    throw "TODO: reconstruct 0x2879060";
}
// XP2 pending 0x2879070
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_RELIGION_MISMATCHING_FOUNDED() const {
    throw "TODO: reconstruct 0x2879070";
}
// XP2 pending 0x2879050
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_STARVATION() const {
    throw "TODO: reconstruct 0x2879050";
}
// XP2 pending 0x264cac0
int GameCore::Game::GlobalParameters::INDUSTRY_NUM_REQUIRED_RESOURCES() const {
    throw "TODO: reconstruct 0x264cac0";
}
// XP2 pending 0x2b25ad0
int GameCore::Game::GlobalParameters::INFLUENCE_TOKENS_FREE_FOR_FIRST_PLAYER_MEET() const {
    throw "TODO: reconstruct 0x2b25ad0";
}
// XP2 pending 0x2b25cb0
int GameCore::Game::GlobalParameters::INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN() const {
    throw "TODO: reconstruct 0x2b25cb0";
}
// XP2 pending 0x2d027c0
int GameCore::Game::GlobalParameters::LAKE_MAX_AREA_SIZE() const {
    throw "TODO: reconstruct 0x2d027c0";
}
// XP2 pending 0x2b25860
int GameCore::Game::GlobalParameters::LEVY_MILITARY_PERCENT_OF_UNIT_PURCHASE_COST() const {
    throw "TODO: reconstruct 0x2b25860";
}
// XP2 pending 0x214f130
int GameCore::Game::GlobalParameters::LEVY_MILITARY_TURN_DURATION() const {
    throw "TODO: reconstruct 0x214f130";
}
// XP2 pending 0x2878d70
int GameCore::Game::GlobalParameters::LOYALTY_AFTER_TRANSFERRED_BY_COMBAT() const {
    throw "TODO: reconstruct 0x2878d70";
}
// XP2 pending 0x2878d50
int GameCore::Game::GlobalParameters::LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_ORIGINAL_OWNER() const {
    throw "TODO: reconstruct 0x2878d50";
}
// XP2 pending 0x2878d60
int GameCore::Game::GlobalParameters::LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_OWNER_BEFORE_OCCUPATION() const {
    throw "TODO: reconstruct 0x2878d60";
}
// XP2 pending 0x2878d90
int GameCore::Game::GlobalParameters::LOYALTY_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY() const {
    throw "TODO: reconstruct 0x2878d90";
}
// XP2 pending 0x2878d80
int GameCore::Game::GlobalParameters::LOYALTY_AFTER_TRANSFERRED_BY_LIBERATION() const {
    throw "TODO: reconstruct 0x2878d80";
}
// XP2 pending 0x2a6c660
float GameCore::Game::GlobalParameters::LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2a6c660";
}
// XP2 pending 0x24298a0
int GameCore::Game::GlobalParameters::LOYALTY_MAXIMUM() const {
    throw "TODO: reconstruct 0x24298a0";
}
// XP2 pending 0x21d66b0
int GameCore::Game::GlobalParameters::LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY() const {
    throw "TODO: reconstruct 0x21d66b0";
}
// XP2 pending 0x2878f90
float GameCore::Game::GlobalParameters::LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_RATIO() const {
    throw "TODO: reconstruct 0x2878f90";
}
// XP2 pending 0x2878f80
int GameCore::Game::GlobalParameters::LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_LOYALTY() const {
    throw "TODO: reconstruct 0x2878f80";
}
// XP2 pending 0x2878fa0
float GameCore::Game::GlobalParameters::LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_RATIO() const {
    throw "TODO: reconstruct 0x2878fa0";
}
// XP2 pending 0x2878ca0
int GameCore::Game::GlobalParameters::LOYALTY_START() const {
    throw "TODO: reconstruct 0x2878ca0";
}
// XP2 pending 0x2be57f0
int GameCore::Game::GlobalParameters::LUXURY_HAPPINESS_LOSS_PER_ERA() const {
    throw "TODO: reconstruct 0x2be57f0";
}
// XP2 pending 0x2be57e0
int GameCore::Game::GlobalParameters::LUXURY_HAPPINESS_MINIMUM() const {
    throw "TODO: reconstruct 0x2be57e0";
}
// XP2 pending 0x2d12e40
int GameCore::Game::GlobalParameters::LUXURY_RESOURCE_FERTILITY() const {
    throw "TODO: reconstruct 0x2d12e40";
}
// XP2 pending 0x2b0d570
int GameCore::Game::GlobalParameters::MAX_GOVERNOR_APPOINTMENTS() const {
    throw "TODO: reconstruct 0x2b0d570";
}
// XP2 pending 0x2100ad0
float GameCore::Game::GlobalParameters::MAYHEM_BUILDING_PILLAGED() const {
    throw "TODO: reconstruct 0x2100ad0";
}
// XP2 pending 0x2100b00
int GameCore::Game::GlobalParameters::MAYHEM_CAPTURE_CIVILIAN() const {
    throw "TODO: reconstruct 0x2100b00";
}
// XP2 pending 0x2100a50
float GameCore::Game::GlobalParameters::MAYHEM_CITY_DEATH() const {
    throw "TODO: reconstruct 0x2100a50";
}
// XP2 pending 0x2100a70
float GameCore::Game::GlobalParameters::MAYHEM_CITY_DEATH_WITH_BARBARIANS() const {
    throw "TODO: reconstruct 0x2100a70";
}
// XP2 pending 0x2100aa0
int GameCore::Game::GlobalParameters::MAYHEM_DECLARATION_OF_WAR() const {
    throw "TODO: reconstruct 0x2100aa0";
}
// XP2 pending 0x2100af0
int GameCore::Game::GlobalParameters::MAYHEM_DENOUNCEMENT() const {
    throw "TODO: reconstruct 0x2100af0";
}
// XP2 pending 0x2100a60
float GameCore::Game::GlobalParameters::MAYHEM_DISTRICT_DEATH() const {
    throw "TODO: reconstruct 0x2100a60";
}
// XP2 pending 0x2100a80
float GameCore::Game::GlobalParameters::MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS() const {
    throw "TODO: reconstruct 0x2100a80";
}
// XP2 pending 0x2100ae0
float GameCore::Game::GlobalParameters::MAYHEM_IMPROVEMENT_PILLAGED() const {
    throw "TODO: reconstruct 0x2100ae0";
}
// XP2 pending 0x2100a90
float GameCore::Game::GlobalParameters::MAYHEM_NUCLEAR_LAUNCH() const {
    throw "TODO: reconstruct 0x2100a90";
}
// XP2 pending 0x2100ac0
int GameCore::Game::GlobalParameters::MAYHEM_PEACE() const {
    throw "TODO: reconstruct 0x2100ac0";
}
// XP2 pending 0x2100ab0
float GameCore::Game::GlobalParameters::MAYHEM_PLAYER_DESTROYED() const {
    throw "TODO: reconstruct 0x2100ab0";
}
// XP2 pending 0x21009c0
float GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT() const {
    throw "TODO: reconstruct 0x21009c0";
}
// XP2 pending 0x2100a20
float GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT_WITH_BARBARIANS() const {
    throw "TODO: reconstruct 0x2100a20";
}
// XP2 pending 0x2100a30
float GameCore::Game::GlobalParameters::MAYHEM_UNIT_DEATH() const {
    throw "TODO: reconstruct 0x2100a30";
}
// XP2 pending 0x2100a40
float GameCore::Game::GlobalParameters::MAYHEM_UNIT_DEATH_WITH_BARBARIANS() const {
    throw "TODO: reconstruct 0x2100a40";
}
// XP2 pending 0x264cf40
int GameCore::Game::GlobalParameters::MONOPOLY_GOLD_BASE_AMOUNT() const {
    throw "TODO: reconstruct 0x264cf40";
}
// XP2 pending 0x264cf90
int GameCore::Game::GlobalParameters::MONOPOLY_GOLD_FROM_FOREIGN_TRADE() const {
    throw "TODO: reconstruct 0x264cf90";
}
// XP2 pending 0x264cf80
int GameCore::Game::GlobalParameters::MONOPOLY_GOLD_MAX_AMOUNT() const {
    throw "TODO: reconstruct 0x264cf80";
}
// XP2 pending 0x264cf60
int GameCore::Game::GlobalParameters::MONOPOLY_GOLD_MED_AMOUNT() const {
    throw "TODO: reconstruct 0x264cf60";
}
// XP2 pending 0x21d6880
int GameCore::Game::GlobalParameters::MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE() const {
    throw "TODO: reconstruct 0x21d6880";
}
// XP2 pending 0x264cf70
int GameCore::Game::GlobalParameters::MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MAX() const {
    throw "TODO: reconstruct 0x264cf70";
}
// XP2 pending 0x264cf50
int GameCore::Game::GlobalParameters::MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MED() const {
    throw "TODO: reconstruct 0x264cf50";
}
// XP2 pending 0x2d12e50
int GameCore::Game::GlobalParameters::MOUNTAIN_ADJACENT_FERTILITY() const {
    throw "TODO: reconstruct 0x2d12e50";
}
// XP2 pending 0x2beefc0
int GameCore::Game::GlobalParameters::MOVEMENT_EMBARK_COST() const {
    throw "TODO: reconstruct 0x2beefc0";
}
// XP2 pending 0x2beef90
int GameCore::Game::GlobalParameters::MOVEMENT_PORTAL_COST() const {
    throw "TODO: reconstruct 0x2beef90";
}
// XP2 pending 0x2beef80
int GameCore::Game::GlobalParameters::MOVEMENT_RIVER_COST() const {
    throw "TODO: reconstruct 0x2beef80";
}
// XP2 pending 0x2c2c370
int GameCore::Game::GlobalParameters::MOVEMENT_WHILE_EMBARKED_BASE() const {
    throw "TODO: reconstruct 0x2c2c370";
}
// XP2 pending 0x21d6500
int GameCore::Game::GlobalParameters::NATIONAL_PARK_AMENITIES_OWNING_CITY() const {
    throw "TODO: reconstruct 0x21d6500";
}
// XP2 pending 0x2b9c890
int GameCore::Game::GlobalParameters::NATIONAL_PARK_GOLD_YIELD_PER_TOURISM() const {
    throw "TODO: reconstruct 0x2b9c890";
}
// XP2 pending 0x2a092c0
int GameCore::Game::GlobalParameters::NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES() const {
    throw "TODO: reconstruct 0x2a092c0";
}
// XP2 pending 0x2d12e60
int GameCore::Game::GlobalParameters::NATURAL_WONDER_ADJACENT_FERTILITY() const {
    throw "TODO: reconstruct 0x2d12e60";
}
// XP2 pending 0x299de50
int GameCore::Game::GlobalParameters::NEXT_ERA_TURN_COUNTDOWN() const {
    throw "TODO: reconstruct 0x299de50";
}
// XP2 pending 0x2bcadb0
int GameCore::Game::GlobalParameters::OCEAN_MIN_WATER_SIZE() const {
    throw "TODO: reconstruct 0x2bcadb0";
}
// XP2 pending 0x2878fb0
int GameCore::Game::GlobalParameters::OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_DOMESTIC_CITY() const {
    throw "TODO: reconstruct 0x2878fb0";
}
// XP2 pending 0x2879170
int GameCore::Game::GlobalParameters::OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_FOREIGN_CITY() const {
    throw "TODO: reconstruct 0x2879170";
}
// XP2 pending 0x2878fc0
int GameCore::Game::GlobalParameters::OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_DOMESTIC_CITY() const {
    throw "TODO: reconstruct 0x2878fc0";
}
// XP2 pending 0x2879180
int GameCore::Game::GlobalParameters::OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_FOREIGN_CITY() const {
    throw "TODO: reconstruct 0x2879180";
}
// XP2 pending 0x2d8de50
int GameCore::Game::GlobalParameters::PARADROP_LONG_RANGE() const {
    throw "TODO: reconstruct 0x2d8de50";
}
// XP2 pending 0x2d8de40
int GameCore::Game::GlobalParameters::PARADROP_SHORT_RANGE() const {
    throw "TODO: reconstruct 0x2d8de40";
}
// XP2 pending 0x2be2580
int GameCore::Game::GlobalParameters::PILLAGE_ADVANCED_MOVEMENT_COST() const {
    throw "TODO: reconstruct 0x2be2580";
}
// XP2 pending 0x28607c0
int GameCore::Game::GlobalParameters::PILLAGE_BUILDING_REPAIR_PERCENT() const {
    throw "TODO: reconstruct 0x28607c0";
}
// XP2 pending 0x2be2590
int GameCore::Game::GlobalParameters::PILLAGE_MOVEMENT_COST() const {
    throw "TODO: reconstruct 0x2be2590";
}
// XP2 pending 0x28897b0
int GameCore::Game::GlobalParameters::PLOT_BUY_BASE_COST() const {
    throw "TODO: reconstruct 0x28897b0";
}
// XP2 pending 0x29aaad0
int GameCore::Game::GlobalParameters::PLOT_CONTAMINATION_DAMAGE_BASE() const {
    throw "TODO: reconstruct 0x29aaad0";
}
// XP2 pending 0x28897a0
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_DISTANCE_DIVISOR() const {
    throw "TODO: reconstruct 0x28897a0";
}
// XP2 pending 0x28830d0
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_DISTANCE_MULTIPLIER() const {
    throw "TODO: reconstruct 0x28830d0";
}
// XP2 pending 0x2883100
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_IMPROVEMENT_COST() const {
    throw "TODO: reconstruct 0x2883100";
}
// XP2 pending 0x28830c0
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_MAX_ACQUIRE_DISTANCE() const {
    throw "TODO: reconstruct 0x28830c0";
}
// XP2 pending 0x2883120
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_NW_COST() const {
    throw "TODO: reconstruct 0x2883120";
}
// XP2 pending 0x2883110
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_RESOURCE_COST() const {
    throw "TODO: reconstruct 0x2883110";
}
// XP2 pending 0x28830e0
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_RING_COST() const {
    throw "TODO: reconstruct 0x28830e0";
}
// XP2 pending 0x28830f0
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_WATER_COST() const {
    throw "TODO: reconstruct 0x28830f0";
}
// XP2 pending 0x2883130
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_YIELD_POINT_COST() const {
    throw "TODO: reconstruct 0x2883130";
}
// XP2 pending 0x2807b10
uint GameCore::Game::GlobalParameters::PLOT_UNIT_LIMIT() const {
    throw "TODO: reconstruct 0x2807b10";
}
// XP2 pending 0x2702d00
int GameCore::Game::GlobalParameters::PLOT_WATER_DAMAGE_BASE() const {
    throw "TODO: reconstruct 0x2702d00";
}
// XP2 pending 0x2889730
int GameCore::Game::GlobalParameters::PURCHASE_DIVISOR() const {
    throw "TODO: reconstruct 0x2889730";
}
// XP2 pending 0x2dd94a0
int GameCore::Game::GlobalParameters::RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST() const {
    throw "TODO: reconstruct 0x2dd94a0";
}
// XP2 pending 0x2a133b0
int GameCore::Game::GlobalParameters::RANDOM_EVENT_START_TURN() const {
    throw "TODO: reconstruct 0x2a133b0";
}
// XP2 pending 0x2ae4710
int GameCore::Game::GlobalParameters::RELIGION_HEALING_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2ae4710";
}
// XP2 pending 0x2d9f000
int GameCore::Game::GlobalParameters::RELIGION_INITIAL_BELIEFS() const {
    throw "TODO: reconstruct 0x2d9f000";
}
// XP2 pending 0x2a179c0
int GameCore::Game::GlobalParameters::RELIGION_PANTHEON_MIN_FAITH() const {
    throw "TODO: reconstruct 0x2a179c0";
}
// XP2 pending 0x2a17da0
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_ADJACENT_CITY_DISTANCE() const {
    throw "TODO: reconstruct 0x2a17da0";
}
// XP2 pending 0x28c5320
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_ADJACENT_PER_TURN_PRESSURE() const {
    throw "TODO: reconstruct 0x28c5320";
}
// XP2 pending 0x28c5300
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP() const {
    throw "TODO: reconstruct 0x28c5300";
}
// XP2 pending 0x2b625e0
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_COMBAT_VICTORY() const {
    throw "TODO: reconstruct 0x2b625e0";
}
// XP2 pending 0x28c5350
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_HOLY_CITY_PRESSURE_MULTIPLIER() const {
    throw "TODO: reconstruct 0x28c5350";
}
// XP2 pending 0x28c5310
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_HOLY_CITY_PRESSURE_PER_POP() const {
    throw "TODO: reconstruct 0x28c5310";
}
// XP2 pending 0x28c5360
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_HOLY_SITE_PRESSURE_MULTIPLIER() const {
    throw "TODO: reconstruct 0x28c5360";
}
// XP2 pending 0x2b624a0
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_RANGE_COMBAT_VICTORY() const {
    throw "TODO: reconstruct 0x2b624a0";
}
// XP2 pending 0x2b625f0
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_RANGE_UNIT_CAPTURE() const {
    throw "TODO: reconstruct 0x2b625f0";
}
// XP2 pending 0x2dadad0
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_STRENGTH_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2dadad0";
}
// XP2 pending 0x2c0d7d0
float GameCore::Game::GlobalParameters::RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_DESTINATION() const {
    throw "TODO: reconstruct 0x2c0d7d0";
}
// XP2 pending 0x2c0d7b0
float GameCore::Game::GlobalParameters::RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_ORIGIN() const {
    throw "TODO: reconstruct 0x2c0d7b0";
}
// XP2 pending 0x2b62600
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_UNIT_CAPTURE() const {
    throw "TODO: reconstruct 0x2b62600";
}
// XP2 pending 0x2d12e70
int GameCore::Game::GlobalParameters::RIVER_FERTILITY() const {
    throw "TODO: reconstruct 0x2d12e70";
}
// XP2 pending 0x2bf3cb0
int GameCore::Game::GlobalParameters::ROCK_BAND_MAX_LEVEL() const {
    throw "TODO: reconstruct 0x2bf3cb0";
}
// XP2 pending 0x2bf3da0
int GameCore::Game::GlobalParameters::ROCK_BAND_MAX_PROMOTIONS() const {
    throw "TODO: reconstruct 0x2bf3da0";
}
// XP2 pending 0x289c450
int GameCore::Game::GlobalParameters::SCIENCE_PERCENTAGE_YIELD_PER_POP() const {
    throw "TODO: reconstruct 0x289c450";
}
// XP2 pending 0x2b85660
int GameCore::Game::GlobalParameters::SCIENCE_VICTORY_POINTS_REQUIRED() const {
    throw "TODO: reconstruct 0x2b85660";
}
// XP2 pending 0x2ab7770
int GameCore::Game::GlobalParameters::SHARE_WAR_GRIEVANCES_ALLY() const {
    throw "TODO: reconstruct 0x2ab7770";
}
// XP2 pending 0x2ab7780
int GameCore::Game::GlobalParameters::SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS() const {
    throw "TODO: reconstruct 0x2ab7780";
}
// XP2 pending 0x2ab7760
int GameCore::Game::GlobalParameters::SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT() const {
    throw "TODO: reconstruct 0x2ab7760";
}
// XP2 pending 0x2d12e80
int GameCore::Game::GlobalParameters::SNOW_ICE_FERTILITY() const {
    throw "TODO: reconstruct 0x2d12e80";
}
// XP2 pending 0x2d13190
int GameCore::Game::GlobalParameters::START_DISTANCE_FERTILITY_EXCLUSION_ZONE() const {
    throw "TODO: reconstruct 0x2d13190";
}
// XP2 pending 0x2d130e0
int GameCore::Game::GlobalParameters::START_DISTANCE_MAJOR_CIVILIZATION() const {
    throw "TODO: reconstruct 0x2d130e0";
}
// XP2 pending 0x2d12ea0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_FERTILITY() const {
    throw "TODO: reconstruct 0x2d12ea0";
}
// XP2 pending 0x2d12eb0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_ADDITIONAL() const {
    throw "TODO: reconstruct 0x2d12eb0";
}
// XP2 pending 0x2d12ec0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_RANGE() const {
    throw "TODO: reconstruct 0x2d12ec0";
}
// XP2 pending 0x21d5900
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE() const {
    throw "TODO: reconstruct 0x21d5900";
}
// XP2 pending 0x2bcd3d0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT() const {
    throw "TODO: reconstruct 0x2bcd3d0";
}
// XP2 pending 0x2bcd3e0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE() const {
    throw "TODO: reconstruct 0x2bcd3e0";
}
// XP2 pending 0x2bcd3f0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT() const {
    throw "TODO: reconstruct 0x2bcd3f0";
}
// XP2 pending 0x2bcd410
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_HEALING() const {
    throw "TODO: reconstruct 0x2bcd410";
}
// XP2 pending 0x2bcd400
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING() const {
    throw "TODO: reconstruct 0x2bcd400";
}
// XP2 pending 0x278e9c0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_ANARCHY() const {
    throw "TODO: reconstruct 0x278e9c0";
}
// XP2 pending 0x2127be0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_CITY() const {
    throw "TODO: reconstruct 0x2127be0";
}
// XP2 pending 0x299e410
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_CIVIC() const {
    throw "TODO: reconstruct 0x299e410";
}
// XP2 pending 0x299e3f0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_TECH() const {
    throw "TODO: reconstruct 0x299e3f0";
}
// XP2 pending 0x299e420
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_CIVIC() const {
    throw "TODO: reconstruct 0x299e420";
}
// XP2 pending 0x299e400
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_TECH() const {
    throw "TODO: reconstruct 0x299e400";
}
// XP2 pending 0x21d68f0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_MISSING_AMENITY() const {
    throw "TODO: reconstruct 0x21d68f0";
}
// XP2 pending 0x278e9b0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_PAST_DARK_AGE() const {
    throw "TODO: reconstruct 0x278e9b0";
}
// XP2 pending 0x278e9a0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE() const {
    throw "TODO: reconstruct 0x278e9a0";
}
// XP2 pending 0x2869bf0
bool GameCore::Game::GlobalParameters::TOURISM_ADVANCED_ERA_WONDER() const {
    throw "TODO: reconstruct 0x2869bf0";
}
// XP2 pending 0x2869be0
int GameCore::Game::GlobalParameters::TOURISM_BASE_FROM_WONDER() const {
    throw "TODO: reconstruct 0x2869be0";
}
// XP2 pending 0x2bf3c60
int GameCore::Game::GlobalParameters::TOURISM_BOMB_WONDER_ADDITIONAL() const {
    throw "TODO: reconstruct 0x2bf3c60";
}
// XP2 pending 0x2a81490
int GameCore::Game::GlobalParameters::TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2a81490";
}
// XP2 pending 0x2a81120
int GameCore::Game::GlobalParameters::TOURISM_CULTURE_PER_CITIZEN() const {
    throw "TODO: reconstruct 0x2a81120";
}
// XP2 pending 0x2a81440
int GameCore::Game::GlobalParameters::TOURISM_DIFFERENT_RELIGION_REDUCTION() const {
    throw "TODO: reconstruct 0x2a81440";
}
// XP2 pending 0x2882d60
int GameCore::Game::GlobalParameters::TOURISM_FROM_HOLY_CITY() const {
    throw "TODO: reconstruct 0x2882d60";
}
// XP2 pending 0x2a81480
int GameCore::Game::GlobalParameters::TOURISM_OPEN_BORDERS_BONUS() const {
    throw "TODO: reconstruct 0x2a81480";
}
// XP2 pending 0x2a81550
int GameCore::Game::GlobalParameters::TOURISM_TOURISM_TO_MOVE_CITIZEN() const {
    throw "TODO: reconstruct 0x2a81550";
}
// XP2 pending 0x2a81470
int GameCore::Game::GlobalParameters::TOURISM_TRADE_ROUTE_BONUS() const {
    throw "TODO: reconstruct 0x2a81470";
}
// XP2 pending 0x2b985a0
int GameCore::Game::GlobalParameters::TRADE_ROUTE_BASE_RANGE() const {
    throw "TODO: reconstruct 0x2b985a0";
}
// XP2 pending 0x2c0d790
int GameCore::Game::GlobalParameters::TRADE_ROUTE_GOLD_CULTURAL_DOMINANCE() const {
    throw "TODO: reconstruct 0x2c0d790";
}
// XP2 pending 0x2b985b0
int GameCore::Game::GlobalParameters::TRADE_ROUTE_LAND_RANGE_REFUEL() const {
    throw "TODO: reconstruct 0x2b985b0";
}
// XP2 pending 0x2c10cf0
bool GameCore::Game::GlobalParameters::TRADE_ROUTE_PLACES_ROADS() const {
    throw "TODO: reconstruct 0x2c10cf0";
}
// XP2 pending 0x2c0d720
float GameCore::Game::GlobalParameters::TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO() const {
    throw "TODO: reconstruct 0x2c0d720";
}
// XP2 pending 0x2c0d090
int GameCore::Game::GlobalParameters::TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE() const {
    throw "TODO: reconstruct 0x2c0d090";
}
// XP2 pending 0x2c0d070
int GameCore::Game::GlobalParameters::TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS() const {
    throw "TODO: reconstruct 0x2c0d070";
}
// XP2 pending 0x2c0d080
int GameCore::Game::GlobalParameters::TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE() const {
    throw "TODO: reconstruct 0x2c0d080";
}
// XP2 pending 0x2c0d0a0
int GameCore::Game::GlobalParameters::TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE() const {
    throw "TODO: reconstruct 0x2c0d0a0";
}
// XP2 pending 0x2c0d510
int GameCore::Game::GlobalParameters::TRADE_ROUTE_TURN_DURATION_BASE() const {
    throw "TODO: reconstruct 0x2c0d510";
}
// XP2 pending 0x2b985c0
int GameCore::Game::GlobalParameters::TRADE_ROUTE_WATER_RANGE_REFUEL() const {
    throw "TODO: reconstruct 0x2b985c0";
}
// XP2 pending 0x2b985e0
int GameCore::Game::GlobalParameters::TRADING_POST_GOLD_IN_FOREIGN_CITY() const {
    throw "TODO: reconstruct 0x2b985e0";
}
// XP2 pending 0x2b985f0
int GameCore::Game::GlobalParameters::TRADING_POST_GOLD_IN_OWN_CITY() const {
    throw "TODO: reconstruct 0x2b985f0";
}
// XP2 pending 0x2d12e90
int GameCore::Game::GlobalParameters::TUNDRA_FERTILITY_MODIFIER() const {
    throw "TODO: reconstruct 0x2d12e90";
}
// XP2 pending 0x27b3a80
float GameCore::Game::GlobalParameters::UNIT_ARMY_COST_MODIFIER() const {
    throw "TODO: reconstruct 0x27b3a80";
}
// XP2 pending 0x27b3a70
float GameCore::Game::GlobalParameters::UNIT_CORPS_COST_MODIFIER() const {
    throw "TODO: reconstruct 0x27b3a70";
}
// XP2 pending 0x2d8ce60
int GameCore::Game::GlobalParameters::UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME() const {
    throw "TODO: reconstruct 0x2d8ce60";
}
// XP2 pending 0x243c550
int GameCore::Game::GlobalParameters::UNIT_MAX_DIRECT_LOYALTY_DAMAGE() const {
    throw "TODO: reconstruct 0x243c550";
}
// XP2 pending 0x2bab2e0
int GameCore::Game::GlobalParameters::UNIT_MAX_STR_REDUCTION_INSUFFICIENT_RESOURCES() const {
    throw "TODO: reconstruct 0x2bab2e0";
}
// XP2 pending 0x2baaa50
bool GameCore::Game::GlobalParameters::UNLOCK_EMBARKATION() const {
    throw "TODO: reconstruct 0x2baaa50";
}
// XP2 pending 0x2bf5440
int GameCore::Game::GlobalParameters::UPGRADE_BASE_COST() const {
    throw "TODO: reconstruct 0x2bf5440";
}
// XP2 pending 0x2bf5470
int GameCore::Game::GlobalParameters::UPGRADE_MINIMUM_COST() const {
    throw "TODO: reconstruct 0x2bf5470";
}
// XP2 pending 0x2bf5490
int GameCore::Game::GlobalParameters::UPGRADE_MINIMUM_COST_LEVY() const {
    throw "TODO: reconstruct 0x2bf5490";
}
// XP2 pending 0x2bf5450
int GameCore::Game::GlobalParameters::UPGRADE_NET_PRODUCTION_PERCENT_COST() const {
    throw "TODO: reconstruct 0x2bf5450";
}
// XP2 pending 0x208ea30
int GameCore::Game::GlobalParameters::WAR_WEARINESS_DECAY_PEACE_DECLARED() const {
    throw "TODO: reconstruct 0x208ea30";
}
// XP2 pending 0x2ab7ae0
int GameCore::Game::GlobalParameters::WAR_WEARINESS_DECAY_TURN_AT_PEACE() const {
    throw "TODO: reconstruct 0x2ab7ae0";
}
// XP2 pending 0x2ab7ad0
int GameCore::Game::GlobalParameters::WAR_WEARINESS_DECAY_TURN_AT_WAR() const {
    throw "TODO: reconstruct 0x2ab7ad0";
}
// XP2 pending 0x2ab7b50
int GameCore::Game::GlobalParameters::WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_AT_WAR_CITY() const {
    throw "TODO: reconstruct 0x2ab7b50";
}
// XP2 pending 0x2ab7bf0
int GameCore::Game::GlobalParameters::WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_FOUNDED_CITY() const {
    throw "TODO: reconstruct 0x2ab7bf0";
}
// XP2 pending 0x2ab7bb0
int GameCore::Game::GlobalParameters::WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY() const {
    throw "TODO: reconstruct 0x2ab7bb0";
}
// XP2 pending 0x28e1230
int GameCore::Game::GlobalParameters::WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS() const {
    throw "TODO: reconstruct 0x28e1230";
}
// XP2 pending 0x28e1240
int GameCore::Game::GlobalParameters::WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS() const {
    throw "TODO: reconstruct 0x28e1240";
}
// XP2 pending 0x28e1250
int GameCore::Game::GlobalParameters::WAR_WEARINESS_PER_UNIT_KILLED() const {
    throw "TODO: reconstruct 0x28e1250";
}
// XP2 pending 0x28e1260
int GameCore::Game::GlobalParameters::WAR_WEARINESS_PER_WMD_LAUNCHED() const {
    throw "TODO: reconstruct 0x28e1260";
}
// XP2 pending 0x208ea20
int GameCore::Game::GlobalParameters::WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS() const {
    throw "TODO: reconstruct 0x208ea20";
}
// XP2 pending 0x28e1280
int GameCore::Game::GlobalParameters::WAR_WEARINESS_WARMONGER_BASE() const {
    throw "TODO: reconstruct 0x28e1280";
}
// XP2 pending 0x2ab7470
int GameCore::Game::GlobalParameters::WARMONGER_CITY_PERCENT_OF_DOW() const {
    throw "TODO: reconstruct 0x2ab7470";
}
// XP2 pending 0x2ab7850
int GameCore::Game::GlobalParameters::WARMONGER_FINAL_MAJOR_CITY_MULTIPLIER() const {
    throw "TODO: reconstruct 0x2ab7850";
}
// XP2 pending 0x2ab7810
int GameCore::Game::GlobalParameters::WARMONGER_LIBERATE_POINTS() const {
    throw "TODO: reconstruct 0x2ab7810";
}
// XP2 pending 0x2ab7440
int GameCore::Game::GlobalParameters::WARMONGER_RAZE_PENALTY_PERCENT() const {
    throw "TODO: reconstruct 0x2ab7440";
}
// XP2 pending 0x2ab8ac0
int GameCore::Game::GlobalParameters::WARMONGER_REDUCTION_IF_AT_WAR() const {
    throw "TODO: reconstruct 0x2ab8ac0";
}
// XP2 pending 0x2ab8ab0
int GameCore::Game::GlobalParameters::WARMONGER_REDUCTION_IF_DENOUNCED() const {
    throw "TODO: reconstruct 0x2ab8ab0";
}
// XP2 pending 0x2ab7880
int GameCore::Game::GlobalParameters::WARMONGER_STOP_OCCUPYING_REFUND_PERCENT() const {
    throw "TODO: reconstruct 0x2ab7880";
}
// XP2 pending 0x2860250
int GameCore::Game::GlobalParameters::WONDER_FREE_TILES_UPON_COMPLETION() const {
    throw "TODO: reconstruct 0x2860250";
}
// XP2 pending 0x2ab88c0
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_ALLIANCE_FAVOR_PER_TURN() const {
    throw "TODO: reconstruct 0x2ab88c0";
}
// XP2 pending 0x2a67790
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_BASELINE_FAVOR_PER_TURN() const {
    throw "TODO: reconstruct 0x2a67790";
}
// XP2 pending 0x2c4eff0
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_INITIAL_ERA() const {
    throw "TODO: reconstruct 0x2c4eff0";
}
// XP2 pending 0x2be2b40
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_MAX_TIME_BETWEEN_MEETINGS() const {
    throw "TODO: reconstruct 0x2be2b40";
}
// XP2 pending 0x2be2b50
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS() const {
    throw "TODO: reconstruct 0x2be2b50";
}
// XP2 pending 0x2939170
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN() const {
    throw "TODO: reconstruct 0x2939170";
}
// XP2 pending 0x2939180
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_REQUEST_FOR_MILITARY_AID_GRIEVANCES_MIN() const {
    throw "TODO: reconstruct 0x2939180";
}
// XP2 pending 0x2c4f040
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_SUZERAIN_FAVOR_PER_TURN() const {
    throw "TODO: reconstruct 0x2c4f040";
}
// XP2 pending 0x2b985d0
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_TRADE_PARTNER_FAVOR_PER_TURN() const {
    throw "TODO: reconstruct 0x2b985d0";
}
// XP2 pending 0x2bf6a70
int GameCore::Game::GlobalParameters::YIELD_FOOD_CITY_TERRAIN_REPLACE() const {
    throw "TODO: reconstruct 0x2bf6a70";
}
// XP2 pending 0x2b14710
int GameCore::Game::GlobalParameters::YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM() const {
    throw "TODO: reconstruct 0x2b14710";
}
// XP2 pending 0x2bf6a80
int GameCore::Game::GlobalParameters::YIELD_PRODUCTION_CITY_TERRAIN_REPLACE() const {
    throw "TODO: reconstruct 0x2bf6a80";
}
// XP2 pending 0x29b0e20
float GameCore::Game::GlobalParameters::GetFloat(Database::IDatabaseQuery1 * pQuery, const char * szName) const {
    throw "TODO: reconstruct 0x29b0e20";
}
// XP2 pending 0x29b0ed0
int GameCore::Game::GlobalParameters::GetInt(Database::IDatabaseQuery1 * pQuery, const char * szName) const {
    throw "TODO: reconstruct 0x29b0ed0";
}
// XP2 pending 0x29b0e80
bool GameCore::Game::GlobalParameters::GetBool(Database::IDatabaseQuery1 * pQuery, const char * szName) const {
    throw "TODO: reconstruct 0x29b0e80";
}
// XP2 pending 0x29b0ca0
bool GameCore::Game::GlobalParameters::Get(Database::IDatabaseQuery1 * pQuery, const char * szName, float * pkValue, float fDefault) const {
    throw "TODO: reconstruct 0x29b0ca0";
}
// XP2 pending 0x29b0f20
bool GameCore::Game::GlobalParameters::Get(Database::IDatabaseQuery1 * pQuery, const char * szName, GameCore::FixedPoint * pkValue, GameCore::FixedPoint xDefault) const {
    throw "TODO: reconstruct 0x29b0f20";
}
// XP2 pending 0x29b0c20
bool GameCore::Game::GlobalParameters::Get(Database::IDatabaseQuery1 * pQuery, const char * szName, int * pkValue, int iDefault) const {
    throw "TODO: reconstruct 0x29b0c20";
}
// XP2 pending 0x29b0da0
bool GameCore::Game::GlobalParameters::Get(Database::IDatabaseQuery1 * pQuery, const char * szName, uint * pkValue, uint uiDefault) const {
    throw "TODO: reconstruct 0x29b0da0";
}
// XP2 pending 0x29b0d20
bool GameCore::Game::GlobalParameters::Get(Database::IDatabaseQuery1 * pQuery, const char * szName, bool * pkValue, bool bDefault) const {
    throw "TODO: reconstruct 0x29b0d20";
}
#endif // XP2 scaffold

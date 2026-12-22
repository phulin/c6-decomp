#include "GameCore/Game/GlobalParameters.hpp"

// Linux XP2 RVA 0x29ad530
GameCore::Game::GlobalParameters::GlobalParameters(::Database::IDatabaseConnection1* pDB) {
    Initialize(pDB);
}

// Linux XP2 RVA 0x1fe4cc0
int GameCore::Game::GlobalParameters::AI_CURRENT_TASK_BIAS() const {
    return m_AI_CURRENT_TASK_BIAS;
}

// Linux XP2 RVA 0x20044f0
int GameCore::Game::GlobalParameters::COMBAT_WOUNDED_DAMAGE_MULTIPLIER() const {
    return m_COMBAT_WOUNDED_DAMAGE_MULTIPLIER;
}

// Linux XP2 RVA 0x2004500
int GameCore::Game::GlobalParameters::COMBAT_CORPS_STRENGTH_MODIFIER() const {
    return m_COMBAT_CORPS_STRENGTH_MODIFIER;
}

// Linux XP2 RVA 0x2004510
int GameCore::Game::GlobalParameters::COMBAT_ARMY_STRENGTH_MODIFIER() const {
    return m_COMBAT_ARMY_STRENGTH_MODIFIER;
}

// Linux XP2 RVA 0x203b5c0
int GameCore::Game::GlobalParameters::FAVOR_COST_FOR_EMERGENCY() const {
    return m_FAVOR_COST_FOR_EMERGENCY;
}

// Linux XP2 RVA 0x206de20
int GameCore::Game::GlobalParameters::AI_TRADE_VALUE_FOR_AID() const {
    return m_AI_TRADE_VALUE_FOR_AID;
}

// Linux XP2 RVA 0x206dea0
int GameCore::Game::GlobalParameters::DIPLOMACY_ALLIANCE_TIME_LIMIT() const {
    return m_DIPLOMACY_ALLIANCE_TIME_LIMIT;
}

// Linux XP2 RVA 0x206dfb0
int GameCore::Game::GlobalParameters::CITY_MIN_DISTANCE_FOR_INCURSION() const {
    return m_CITY_MIN_DISTANCE_FOR_INCURSION;
}

// Linux XP2 RVA 0x206e1f0
int GameCore::Game::GlobalParameters::DIPLOMACY_VISIBILITY_TO_SEE_THREAT() const {
    return m_DIPLOMACY_VISIBILITY_TO_SEE_THREAT;
}

// Linux XP2 RVA 0x206e210
int GameCore::Game::GlobalParameters::DIPLOMACY_VISIBILITY_TO_SEE_TRUST() const {
    return m_DIPLOMACY_VISIBILITY_TO_SEE_TRUST;
}

// Linux XP2 RVA 0x208ea20
int GameCore::Game::GlobalParameters::WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS() const {
    return m_WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS;
}

// Linux XP2 RVA 0x208ea30
int GameCore::Game::GlobalParameters::WAR_WEARINESS_DECAY_PEACE_DECLARED() const {
    return m_WAR_WEARINESS_DECAY_PEACE_DECLARED;
}

// Linux XP2 RVA 0x208ea50
int GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_PEACE_OFFERS() const {
    return m_AI_TURNS_BETWEEN_PEACE_OFFERS;
}

// Linux XP2 RVA 0x208ebf0
int GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_TRADES() const {
    return m_AI_TURNS_BETWEEN_TRADES;
}

// Linux XP2 RVA 0x20dec00
float GameCore::Game::GlobalParameters::COMBAT_POWER_SCALING() const {
    return m_COMBAT_POWER_SCALING;
}

// Linux XP2 RVA 0x20df1a0
float GameCore::Game::GlobalParameters::AI_ZONE_OF_CONTROL_DISCOUNT() const {
    return m_AI_ZONE_OF_CONTROL_DISCOUNT;
}

// Linux XP2 RVA 0x21009c0
float GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT() const {
    return m_MAYHEM_UNIT_COMBAT;
}

// Linux XP2 RVA 0x2100a20
float GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT_WITH_BARBARIANS() const {
    return m_MAYHEM_UNIT_COMBAT_WITH_BARBARIANS;
}

// Linux XP2 RVA 0x2100a30
float GameCore::Game::GlobalParameters::MAYHEM_UNIT_DEATH() const {
    return m_MAYHEM_UNIT_DEATH;
}

// Linux XP2 RVA 0x2100a40
float GameCore::Game::GlobalParameters::MAYHEM_UNIT_DEATH_WITH_BARBARIANS() const {
    return m_MAYHEM_UNIT_DEATH_WITH_BARBARIANS;
}

// Linux XP2 RVA 0x2100a50
float GameCore::Game::GlobalParameters::MAYHEM_CITY_DEATH() const {
    return m_MAYHEM_CITY_DEATH;
}

// Linux XP2 RVA 0x2100a60
float GameCore::Game::GlobalParameters::MAYHEM_DISTRICT_DEATH() const {
    return m_MAYHEM_DISTRICT_DEATH;
}

// Linux XP2 RVA 0x2100a70
float GameCore::Game::GlobalParameters::MAYHEM_CITY_DEATH_WITH_BARBARIANS() const {
    return m_MAYHEM_CITY_DEATH_WITH_BARBARIANS;
}

// Linux XP2 RVA 0x2100a80
float GameCore::Game::GlobalParameters::MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS() const {
    return m_MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS;
}

// Linux XP2 RVA 0x2100a90
float GameCore::Game::GlobalParameters::MAYHEM_NUCLEAR_LAUNCH() const {
    return m_MAYHEM_NUCLEAR_LAUNCH;
}

// Linux XP2 RVA 0x2100aa0
int GameCore::Game::GlobalParameters::MAYHEM_DECLARATION_OF_WAR() const {
    return m_MAYHEM_DECLARATION_OF_WAR;
}

// Linux XP2 RVA 0x2100ab0
float GameCore::Game::GlobalParameters::MAYHEM_PLAYER_DESTROYED() const {
    return m_MAYHEM_PLAYER_DESTROYED;
}

// Linux XP2 RVA 0x2100ac0
int GameCore::Game::GlobalParameters::MAYHEM_PEACE() const {
    return m_MAYHEM_PEACE;
}

// Linux XP2 RVA 0x2100ad0
float GameCore::Game::GlobalParameters::MAYHEM_BUILDING_PILLAGED() const {
    return m_MAYHEM_BUILDING_PILLAGED;
}

// Linux XP2 RVA 0x2100ae0
float GameCore::Game::GlobalParameters::MAYHEM_IMPROVEMENT_PILLAGED() const {
    return m_MAYHEM_IMPROVEMENT_PILLAGED;
}

// Linux XP2 RVA 0x2100af0
int GameCore::Game::GlobalParameters::MAYHEM_DENOUNCEMENT() const {
    return m_MAYHEM_DENOUNCEMENT;
}

// Linux XP2 RVA 0x2100b00
int GameCore::Game::GlobalParameters::MAYHEM_CAPTURE_CIVILIAN() const {
    return m_MAYHEM_CAPTURE_CIVILIAN;
}

// Linux XP2 RVA 0x2101ba0
float GameCore::Game::GlobalParameters::AI_DISCOUNT_RATE() const {
    return m_AI_DISCOUNT_RATE;
}

// Linux XP2 RVA 0x2127be0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_CITY() const {
    return m_THRESHOLD_SHIFT_PER_CITY;
}

// Linux XP2 RVA 0x2127c50
int GameCore::Game::GlobalParameters::AI_ISLAND_COAST_PERCENTAGE() const {
    return m_AI_ISLAND_COAST_PERCENTAGE;
}

// Linux XP2 RVA 0x212a130
int GameCore::Game::GlobalParameters::CITY_MIN_RANGE() const {
    return m_CITY_MIN_RANGE;
}

// Linux XP2 RVA 0x213ce20
int GameCore::Game::GlobalParameters::COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER() const {
    return m_COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER;
}

// Linux XP2 RVA 0x214f130
int GameCore::Game::GlobalParameters::LEVY_MILITARY_TURN_DURATION() const {
    return m_LEVY_MILITARY_TURN_DURATION;
}

// Linux XP2 RVA 0x2167850
int GameCore::Game::GlobalParameters::COMBAT_HEAL_CITY_GARRISON() const {
    return m_COMBAT_HEAL_CITY_GARRISON;
}

// Linux XP2 RVA 0x21acb50
int GameCore::Game::GlobalParameters::BARBARIAN_DEFENSE_ALL_UNITS() const {
    return m_BARBARIAN_DEFENSE_ALL_UNITS;
}

// Linux XP2 RVA 0x21acb60
int GameCore::Game::GlobalParameters::BARBARIAN_DEFENSE_RANGED_UNITS() const {
    return m_BARBARIAN_DEFENSE_RANGED_UNITS;
}

// Linux XP2 RVA 0x21c1170
int GameCore::Game::GlobalParameters::COMBAT_MAX_HIT_POINTS() const {
    return m_COMBAT_MAX_HIT_POINTS;
}

// Linux XP2 RVA 0x21d5900
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE() const {
    return m_STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE;
}

// Linux XP2 RVA 0x21d5980
int GameCore::Game::GlobalParameters::CITY_POPULATION_AQUEDUCT_BOOST() const {
    return m_CITY_POPULATION_AQUEDUCT_BOOST;
}

// Linux XP2 RVA 0x21d6330
int GameCore::Game::GlobalParameters::EXPERIENCE_PROMOTE_HEALED() const {
    return m_EXPERIENCE_PROMOTE_HEALED;
}

// Linux XP2 RVA 0x21d6500
int GameCore::Game::GlobalParameters::NATIONAL_PARK_AMENITIES_OWNING_CITY() const {
    return m_NATIONAL_PARK_AMENITIES_OWNING_CITY;
}

// Linux XP2 RVA 0x21d66b0
int GameCore::Game::GlobalParameters::LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY() const {
    return m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY;
}

// Linux XP2 RVA 0x21d67d0
int GameCore::Game::GlobalParameters::GAME_COST_ESCALATION() const {
    return m_GAME_COST_ESCALATION;
}

// Linux XP2 RVA 0x21d6880
int GameCore::Game::GlobalParameters::MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE() const {
    return m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE;
}

// Linux XP2 RVA 0x21d68f0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_MISSING_AMENITY() const {
    return m_THRESHOLD_SHIFT_PER_MISSING_AMENITY;
}

// Linux XP2 RVA 0x24298a0
int GameCore::Game::GlobalParameters::LOYALTY_MAXIMUM() const {
    return m_LOYALTY_MAXIMUM;
}

// Linux XP2 RVA 0x242d270
int GameCore::Game::GlobalParameters::DIPLOMACY_ADJACENT_EMPIRE_RANGE() const {
    return m_DIPLOMACY_ADJACENT_EMPIRE_RANGE;
}

// Linux XP2 RVA 0x242d280
int GameCore::Game::GlobalParameters::DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED() const {
    return m_DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED;
}

// Linux XP2 RVA 0x243c550
int GameCore::Game::GlobalParameters::UNIT_MAX_DIRECT_LOYALTY_DAMAGE() const {
    return m_UNIT_MAX_DIRECT_LOYALTY_DAMAGE;
}

// Linux XP2 RVA 0x263cda0
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_CIV_CONVERSION_POINTS_STANDARD() const {
    return m_BARBARIAN_CLANS_CIV_CONVERSION_POINTS_STANDARD;
}

// Linux XP2 RVA 0x263cf20
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD() const {
    return m_BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD;
}

// Linux XP2 RVA 0x263d4b0
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_UNIQUE_UNIT_STRENGTH_RANGE() const {
    return m_BARBARIAN_CLANS_UNIQUE_UNIT_STRENGTH_RANGE;
}

// Linux XP2 RVA 0x263db40
float GameCore::Game::GlobalParameters::BARBARIAN_CLANS_HIRE_COST_SCALAR() const {
    return m_BARBARIAN_CLANS_HIRE_COST_SCALAR;
}

// Linux XP2 RVA 0x263db50
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_BRIBE_COST_PER_CITY() const {
    return m_BARBARIAN_CLANS_BRIBE_COST_PER_CITY;
}

// Linux XP2 RVA 0x263db60
float GameCore::Game::GlobalParameters::BARBARIAN_CLANS_RANSOM_COST_SCALAR() const {
    return m_BARBARIAN_CLANS_RANSOM_COST_SCALAR;
}

// Linux XP2 RVA 0x264cac0
int GameCore::Game::GlobalParameters::INDUSTRY_NUM_REQUIRED_RESOURCES() const {
    return m_INDUSTRY_NUM_REQUIRED_RESOURCES;
}

// Linux XP2 RVA 0x264caf0
int GameCore::Game::GlobalParameters::CORPORATION_NUM_REQUIRED_RESOURCES() const {
    return m_CORPORATION_NUM_REQUIRED_RESOURCES;
}

// Linux XP2 RVA 0x264cf40
int GameCore::Game::GlobalParameters::MONOPOLY_GOLD_BASE_AMOUNT() const {
    return m_MONOPOLY_GOLD_BASE_AMOUNT;
}

// Linux XP2 RVA 0x264cf50
int GameCore::Game::GlobalParameters::MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MED() const {
    return m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MED;
}

// Linux XP2 RVA 0x264cf60
int GameCore::Game::GlobalParameters::MONOPOLY_GOLD_MED_AMOUNT() const {
    return m_MONOPOLY_GOLD_MED_AMOUNT;
}

// Linux XP2 RVA 0x264cf70
int GameCore::Game::GlobalParameters::MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MAX() const {
    return m_MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MAX;
}

// Linux XP2 RVA 0x264cf80
int GameCore::Game::GlobalParameters::MONOPOLY_GOLD_MAX_AMOUNT() const {
    return m_MONOPOLY_GOLD_MAX_AMOUNT;
}

// Linux XP2 RVA 0x264cf90
int GameCore::Game::GlobalParameters::MONOPOLY_GOLD_FROM_FOREIGN_TRADE() const {
    return m_MONOPOLY_GOLD_FROM_FOREIGN_TRADE;
}

// Linux XP2 RVA 0x265a600
int GameCore::Game::GlobalParameters::HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD() const {
    return m_HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD;
}

// Linux XP2 RVA 0x265b150
int GameCore::Game::GlobalParameters::HERO_LOST_CLAIM_SALVAGE_PERCENT() const {
    return m_HERO_LOST_CLAIM_SALVAGE_PERCENT;
}

// Linux XP2 RVA 0x269ede0
int GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_MIN_TURN_STANDARD() const {
    return m_HERO_AI_DISCOVERY_MIN_TURN_STANDARD;
}

// Linux XP2 RVA 0x269edf0
int GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD() const {
    return m_HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD;
}

// Linux XP2 RVA 0x269ee00
int GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_GOODY_HUT() const {
    return m_HERO_DISCOVER_CHANCE_GOODY_HUT;
}

// Linux XP2 RVA 0x269ee10
int GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN() const {
    return m_HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN;
}

// Linux XP2 RVA 0x269ee20
int GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE() const {
    return m_HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE;
}

// Linux XP2 RVA 0x269ee30
int GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_NEW_CONTINENT() const {
    return m_HERO_DISCOVER_CHANCE_NEW_CONTINENT;
}

// Linux XP2 RVA 0x269ee40
int GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_NATURAL_WONDER() const {
    return m_HERO_DISCOVER_CHANCE_NATURAL_WONDER;
}

// Linux XP2 RVA 0x269eeb0
int GameCore::Game::GlobalParameters::HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD() const {
    return m_HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD;
}

// Linux XP2 RVA 0x2702d00
int GameCore::Game::GlobalParameters::PLOT_WATER_DAMAGE_BASE() const {
    return m_PLOT_WATER_DAMAGE_BASE;
}

// Linux XP2 RVA 0x2747490
int GameCore::Game::GlobalParameters::ALLIANCE_LEVEL_COUNT() const {
    return m_ALLIANCE_LEVEL_COUNT;
}

// Linux XP2 RVA 0x27474d0
int GameCore::Game::GlobalParameters::DIPLOMACY_PEACE_MIN_TURNS() const {
    return m_DIPLOMACY_PEACE_MIN_TURNS;
}

// Linux XP2 RVA 0x27474e0
int GameCore::Game::GlobalParameters::DIPLOMACY_DENOUNCE_TIME_LIMIT() const {
    return m_DIPLOMACY_DENOUNCE_TIME_LIMIT;
}

// Linux XP2 RVA 0x278e9a0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE() const {
    return m_THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE;
}

// Linux XP2 RVA 0x278e9b0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_PAST_DARK_AGE() const {
    return m_THRESHOLD_SHIFT_PER_PAST_DARK_AGE;
}

// Linux XP2 RVA 0x278e9c0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_ANARCHY() const {
    return m_THRESHOLD_SHIFT_PER_ANARCHY;
}

// Linux XP2 RVA 0x27b3a70
float GameCore::Game::GlobalParameters::UNIT_CORPS_COST_MODIFIER() const {
    return m_UNIT_CORPS_COST_MODIFIER;
}

// Linux XP2 RVA 0x27b3a80
float GameCore::Game::GlobalParameters::UNIT_ARMY_COST_MODIFIER() const {
    return m_UNIT_ARMY_COST_MODIFIER;
}

// Linux XP2 RVA 0x27cf1b0
int GameCore::Game::GlobalParameters::ALLIANCE_LEVEL_TWO_XP() const {
    return m_ALLIANCE_LEVEL_TWO_XP;
}

// Linux XP2 RVA 0x27cf1c0
int GameCore::Game::GlobalParameters::ALLIANCE_LEVEL_THREE_XP() const {
    return m_ALLIANCE_LEVEL_THREE_XP;
}

// Linux XP2 RVA 0x2807b10
uint GameCore::Game::GlobalParameters::PLOT_UNIT_LIMIT() const {
    return m_PLOT_UNIT_LIMIT;
}

// Linux XP2 RVA 0x281a3c0
bool GameCore::Game::GlobalParameters::COMBAT_CITIES_OCCUPIED_FOREVER() const {
    return m_COMBAT_CITIES_OCCUPIED_FOREVER;
}

// Linux XP2 RVA 0x2829490
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_CIV_CONVERSION_INCREMENT_CHANCE() const {
    return m_BARBARIAN_CLANS_CIV_CONVERSION_INCREMENT_CHANCE;
}

// Linux XP2 RVA 0x28294a0
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_TECH_STEAL_INTERVAL_STANDARD() const {
    return m_BARBARIAN_CLANS_TECH_STEAL_INTERVAL_STANDARD;
}

// Linux XP2 RVA 0x28294b0
int GameCore::Game::GlobalParameters::BARBARIAN_CLANS_TECH_STEAL_VARIANCE_STANDARD() const {
    return m_BARBARIAN_CLANS_TECH_STEAL_VARIANCE_STANDARD;
}

// Linux XP2 RVA 0x2829570
int GameCore::Game::GlobalParameters::BARBARIAN_BOLDNESS_PER_TURN() const {
    return m_BARBARIAN_BOLDNESS_PER_TURN;
}

// Linux XP2 RVA 0x28297a0
int GameCore::Game::GlobalParameters::BARBARIAN_BOLDNESS_PER_KILL() const {
    return m_BARBARIAN_BOLDNESS_PER_KILL;
}

// Linux XP2 RVA 0x28297b0
int GameCore::Game::GlobalParameters::BARBARIAN_BOLDNESS_PER_SCOUT_LOST() const {
    return m_BARBARIAN_BOLDNESS_PER_SCOUT_LOST;
}

// Linux XP2 RVA 0x28297c0
int GameCore::Game::GlobalParameters::BARBARIAN_BOLDNESS_PER_UNIT_LOST() const {
    return m_BARBARIAN_BOLDNESS_PER_UNIT_LOST;
}

// Linux XP2 RVA 0x28325b0
int GameCore::Game::GlobalParameters::BARBARIAN_CAMP_MAX_PER_MAJOR_CIV() const {
    return m_BARBARIAN_CAMP_MAX_PER_MAJOR_CIV;
}

// Linux XP2 RVA 0x2832ca0
int GameCore::Game::GlobalParameters::BARBARIAN_MAX_THROTTLE_PER_RAID() const {
    return m_BARBARIAN_MAX_THROTTLE_PER_RAID;
}

// Linux XP2 RVA 0x2832cb0
int GameCore::Game::GlobalParameters::BARBARIAN_LOWER_THROTTLE_PER_DIFFICULTY() const {
    return m_BARBARIAN_LOWER_THROTTLE_PER_DIFFICULTY;
}

// Linux XP2 RVA 0x2832d20
int GameCore::Game::GlobalParameters::BARBARIAN_TECH_PERCENT() const {
    return m_BARBARIAN_TECH_PERCENT;
}

// Linux XP2 RVA 0x2832d90
int GameCore::Game::GlobalParameters::BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD() const {
    return m_BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD;
}

// Linux XP2 RVA 0x2832f30
int GameCore::Game::GlobalParameters::BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP() const {
    return m_BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP;
}

// Linux XP2 RVA 0x2832f50
int GameCore::Game::GlobalParameters::BARBARIAN_CAMP_MINIMUM_DISTANCE_CITY() const {
    return m_BARBARIAN_CAMP_MINIMUM_DISTANCE_CITY;
}

// Linux XP2 RVA 0x2832f60
int GameCore::Game::GlobalParameters::BARBARIAN_CAMP_EXTRA_DISTANCE_PER_LOW_DIFFICULTY() const {
    return m_BARBARIAN_CAMP_EXTRA_DISTANCE_PER_LOW_DIFFICULTY;
}

// Linux XP2 RVA 0x285f850
int GameCore::Game::GlobalParameters::COMBAT_HEAL_CITY_OUTER_DEFENSES() const {
    return m_COMBAT_HEAL_CITY_OUTER_DEFENSES;
}

// Linux XP2 RVA 0x285fa60
bool GameCore::Game::GlobalParameters::CITY_CENTER_TRAIN_WHEN_CONTAMINATED() const {
    return m_CITY_CENTER_TRAIN_WHEN_CONTAMINATED;
}

// Linux XP2 RVA 0x285fc70
int GameCore::Game::GlobalParameters::COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN() const {
    return m_COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN;
}

// Linux XP2 RVA 0x285fce0
int GameCore::Game::GlobalParameters::DISTRICT_POPULATION_REQUIRED_PER() const {
    return m_DISTRICT_POPULATION_REQUIRED_PER;
}

// Linux XP2 RVA 0x2860250
int GameCore::Game::GlobalParameters::WONDER_FREE_TILES_UPON_COMPLETION() const {
    return m_WONDER_FREE_TILES_UPON_COMPLETION;
}

// Linux XP2 RVA 0x28607c0
int GameCore::Game::GlobalParameters::PILLAGE_BUILDING_REPAIR_PERCENT() const {
    return m_PILLAGE_BUILDING_REPAIR_PERCENT;
}

// Linux XP2 RVA 0x2869be0
int GameCore::Game::GlobalParameters::TOURISM_BASE_FROM_WONDER() const {
    return m_TOURISM_BASE_FROM_WONDER;
}

// Linux XP2 RVA 0x2869bf0
bool GameCore::Game::GlobalParameters::TOURISM_ADVANCED_ERA_WONDER() const {
    return m_TOURISM_ADVANCED_ERA_WONDER;
}

// Linux XP2 RVA 0x2871090
int GameCore::Game::GlobalParameters::CITY_NORMAL_PLOT_WORKER_CAPACITY() const {
    return m_CITY_NORMAL_PLOT_WORKER_CAPACITY;
}

// Linux XP2 RVA 0x2878ca0
int GameCore::Game::GlobalParameters::LOYALTY_START() const {
    return m_LOYALTY_START;
}

// Linux XP2 RVA 0x2878d50
int GameCore::Game::GlobalParameters::LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_ORIGINAL_OWNER() const {
    return m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_ORIGINAL_OWNER;
}

// Linux XP2 RVA 0x2878d60
int GameCore::Game::GlobalParameters::LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_OWNER_BEFORE_OCCUPATION() const {
    return m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_OWNER_BEFORE_OCCUPATION;
}

// Linux XP2 RVA 0x2878d70
int GameCore::Game::GlobalParameters::LOYALTY_AFTER_TRANSFERRED_BY_COMBAT() const {
    return m_LOYALTY_AFTER_TRANSFERRED_BY_COMBAT;
}

// Linux XP2 RVA 0x2878d80
int GameCore::Game::GlobalParameters::LOYALTY_AFTER_TRANSFERRED_BY_LIBERATION() const {
    return m_LOYALTY_AFTER_TRANSFERRED_BY_LIBERATION;
}

// Linux XP2 RVA 0x2878d90
int GameCore::Game::GlobalParameters::LOYALTY_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY() const {
    return m_LOYALTY_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY;
}

// Linux XP2 RVA 0x2878f70
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF() const {
    return m_CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF;
}

// Linux XP2 RVA 0x2878f80
int GameCore::Game::GlobalParameters::LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_LOYALTY() const {
    return m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_LOYALTY;
}

// Linux XP2 RVA 0x2878f90
float GameCore::Game::GlobalParameters::LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_RATIO() const {
    return m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_RATIO;
}

// Linux XP2 RVA 0x2878fa0
float GameCore::Game::GlobalParameters::LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_RATIO() const {
    return m_LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_RATIO;
}

// Linux XP2 RVA 0x2878fb0
int GameCore::Game::GlobalParameters::OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_DOMESTIC_CITY() const {
    return m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_DOMESTIC_CITY;
}

// Linux XP2 RVA 0x2878fc0
int GameCore::Game::GlobalParameters::OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_DOMESTIC_CITY() const {
    return m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_DOMESTIC_CITY;
}

// Linux XP2 RVA 0x2878ff0
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_PRESSURE_CAPITAL() const {
    return m_CITIZEN_IDENTITY_PRESSURE_CAPITAL;
}

// Linux XP2 RVA 0x2879000
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_MARTIAL_LAW() const {
    return m_IDENTITY_PER_TURN_FROM_MARTIAL_LAW;
}

// Linux XP2 RVA 0x2879020
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_OCCUPATION_MULTIPLIER() const {
    return m_IDENTITY_PER_TURN_FROM_OCCUPATION_MULTIPLIER;
}

// Linux XP2 RVA 0x2879030
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_OCCUPATION_MIN() const {
    return m_IDENTITY_PER_TURN_FROM_OCCUPATION_MIN;
}

// Linux XP2 RVA 0x2879040
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_OCCUPATION_MAX() const {
    return m_IDENTITY_PER_TURN_FROM_OCCUPATION_MAX;
}

// Linux XP2 RVA 0x2879050
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_STARVATION() const {
    return m_IDENTITY_PER_TURN_FROM_STARVATION;
}

// Linux XP2 RVA 0x2879060
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_RELIGION_MATCHING_FOUNDED() const {
    return m_IDENTITY_PER_TURN_FROM_RELIGION_MATCHING_FOUNDED;
}

// Linux XP2 RVA 0x2879070
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_RELIGION_MISMATCHING_FOUNDED() const {
    return m_IDENTITY_PER_TURN_FROM_RELIGION_MISMATCHING_FOUNDED;
}

// Linux XP2 RVA 0x2879080
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_HIGHEST_INFLUENCE_TOKENS_PER_TOKEN() const {
    return m_IDENTITY_PER_TURN_FROM_HIGHEST_INFLUENCE_TOKENS_PER_TOKEN;
}

// Linux XP2 RVA 0x2879090
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_ORIGINAL_OWNER_ON_FREE_CITY() const {
    return m_IDENTITY_PER_TURN_FROM_ORIGINAL_OWNER_ON_FREE_CITY;
}

// Linux XP2 RVA 0x28790a0
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_OWNER_BEFORE_OCCUPATION_ON_FREE_CITY() const {
    return m_IDENTITY_PER_TURN_FROM_OWNER_BEFORE_OCCUPATION_ON_FREE_CITY;
}

// Linux XP2 RVA 0x28790b0
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_FREE_CITIES() const {
    return m_IDENTITY_PER_TURN_FROM_FREE_CITIES;
}

// Linux XP2 RVA 0x28790c0
int GameCore::Game::GlobalParameters::IDENTITY_PER_TURN_FROM_CITY_STATES() const {
    return m_IDENTITY_PER_TURN_FROM_CITY_STATES;
}

// Linux XP2 RVA 0x28790d0
int GameCore::Game::GlobalParameters::CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MINIMUM() const {
    return m_CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MINIMUM;
}

// Linux XP2 RVA 0x28790e0
int GameCore::Game::GlobalParameters::CAPITAL_IDENTITY_PRESSURE_MAXIMUM() const {
    return m_CAPITAL_IDENTITY_PRESSURE_MAXIMUM;
}

// Linux XP2 RVA 0x28790f0
int GameCore::Game::GlobalParameters::CAPITAL_IDENTITY_PRESSURE_MINIMUM() const {
    return m_CAPITAL_IDENTITY_PRESSURE_MINIMUM;
}

// Linux XP2 RVA 0x2879170
int GameCore::Game::GlobalParameters::OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_FOREIGN_CITY() const {
    return m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_FOREIGN_CITY;
}

// Linux XP2 RVA 0x2879180
int GameCore::Game::GlobalParameters::OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_FOREIGN_CITY() const {
    return m_OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_FOREIGN_CITY;
}

// Linux XP2 RVA 0x28791a0
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_PRESSURE_MOD_CULTURAL_DOMINANCE() const {
    return m_CITIZEN_IDENTITY_PRESSURE_MOD_CULTURAL_DOMINANCE;
}

// Linux XP2 RVA 0x2879970
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_GREAT_WORK_RADIUS_CUTOFF() const {
    return m_CITIZEN_IDENTITY_GREAT_WORK_RADIUS_CUTOFF;
}

// Linux XP2 RVA 0x2879e60
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_WONDER_RADIUS_CUTOFF() const {
    return m_CITIZEN_IDENTITY_WONDER_RADIUS_CUTOFF;
}

// Linux XP2 RVA 0x287ece0
int GameCore::Game::GlobalParameters::CITIZEN_IDENTITY_PRESSURE_BASE() const {
    return m_CITIZEN_IDENTITY_PRESSURE_BASE;
}

// Linux XP2 RVA 0x2882d60
int GameCore::Game::GlobalParameters::TOURISM_FROM_HOLY_CITY() const {
    return m_TOURISM_FROM_HOLY_CITY;
}

// Linux XP2 RVA 0x2883080
int GameCore::Game::GlobalParameters::CULTURE_COST_FIRST_PLOT() const {
    return m_CULTURE_COST_FIRST_PLOT;
}

// Linux XP2 RVA 0x2883090
float GameCore::Game::GlobalParameters::CULTURE_COST_LATER_PLOT_EXPONENT() const {
    return m_CULTURE_COST_LATER_PLOT_EXPONENT;
}

// Linux XP2 RVA 0x28830a0
int GameCore::Game::GlobalParameters::CULTURE_COST_LATER_PLOT_MULTIPLIER() const {
    return m_CULTURE_COST_LATER_PLOT_MULTIPLIER;
}

// Linux XP2 RVA 0x28830c0
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_MAX_ACQUIRE_DISTANCE() const {
    return m_PLOT_INFLUENCE_MAX_ACQUIRE_DISTANCE;
}

// Linux XP2 RVA 0x28830d0
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_DISTANCE_MULTIPLIER() const {
    return m_PLOT_INFLUENCE_DISTANCE_MULTIPLIER;
}

// Linux XP2 RVA 0x28830e0
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_RING_COST() const {
    return m_PLOT_INFLUENCE_RING_COST;
}

// Linux XP2 RVA 0x28830f0
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_WATER_COST() const {
    return m_PLOT_INFLUENCE_WATER_COST;
}

// Linux XP2 RVA 0x2883100
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_IMPROVEMENT_COST() const {
    return m_PLOT_INFLUENCE_IMPROVEMENT_COST;
}

// Linux XP2 RVA 0x2883110
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_RESOURCE_COST() const {
    return m_PLOT_INFLUENCE_RESOURCE_COST;
}

// Linux XP2 RVA 0x2883120
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_NW_COST() const {
    return m_PLOT_INFLUENCE_NW_COST;
}

// Linux XP2 RVA 0x2883130
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_YIELD_POINT_COST() const {
    return m_PLOT_INFLUENCE_YIELD_POINT_COST;
}

// Linux XP2 RVA 0x2889730
int GameCore::Game::GlobalParameters::PURCHASE_DIVISOR() const {
    return m_PURCHASE_DIVISOR;
}

// Linux XP2 RVA 0x2889790
int GameCore::Game::GlobalParameters::CITY_MAX_BUY_PLOT_RANGE() const {
    return m_CITY_MAX_BUY_PLOT_RANGE;
}

// Linux XP2 RVA 0x28897a0
int GameCore::Game::GlobalParameters::PLOT_INFLUENCE_DISTANCE_DIVISOR() const {
    return m_PLOT_INFLUENCE_DISTANCE_DIVISOR;
}

// Linux XP2 RVA 0x28897b0
int GameCore::Game::GlobalParameters::PLOT_BUY_BASE_COST() const {
    return m_PLOT_BUY_BASE_COST;
}

// Linux XP2 RVA 0x288c5c0
float GameCore::Game::GlobalParameters::CITY_GROWTH_OCCUPATION_MULTIPLIER() const {
    return m_CITY_GROWTH_OCCUPATION_MULTIPLIER;
}

// Linux XP2 RVA 0x288c660
int GameCore::Game::GlobalParameters::CITY_POPULATION_NO_WATER() const {
    return m_CITY_POPULATION_NO_WATER;
}

// Linux XP2 RVA 0x288c690
int GameCore::Game::GlobalParameters::CITY_POPULATION_RIVER_LAKE() const {
    return m_CITY_POPULATION_RIVER_LAKE;
}

// Linux XP2 RVA 0x288c6a0
int GameCore::Game::GlobalParameters::CITY_POPULATION_COAST() const {
    return m_CITY_POPULATION_COAST;
}

// Linux XP2 RVA 0x288c6b0
int GameCore::Game::GlobalParameters::CITY_POPULATION_AQUEDUCT_MIN() const {
    return m_CITY_POPULATION_AQUEDUCT_MIN;
}

// Linux XP2 RVA 0x289c450
int GameCore::Game::GlobalParameters::SCIENCE_PERCENTAGE_YIELD_PER_POP() const {
    return m_SCIENCE_PERCENTAGE_YIELD_PER_POP;
}

// Linux XP2 RVA 0x289c460
int GameCore::Game::GlobalParameters::CULTURE_PERCENTAGE_YIELD_PER_POP() const {
    return m_CULTURE_PERCENTAGE_YIELD_PER_POP;
}

// Linux XP2 RVA 0x289c480
int GameCore::Game::GlobalParameters::GOLD_PERCENTAGE_YIELD_PER_UNASSIGNED_POP() const {
    return m_GOLD_PERCENTAGE_YIELD_PER_UNASSIGNED_POP;
}

// Linux XP2 RVA 0x28bcf10
int GameCore::Game::GlobalParameters::CITY_CAPTURED_DAMAGE_PERCENTAGE() const {
    return m_CITY_CAPTURED_DAMAGE_PERCENTAGE;
}

// Linux XP2 RVA 0x28c5300
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP() const {
    return m_RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP;
}

// Linux XP2 RVA 0x28c5310
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_HOLY_CITY_PRESSURE_PER_POP() const {
    return m_RELIGION_SPREAD_HOLY_CITY_PRESSURE_PER_POP;
}

// Linux XP2 RVA 0x28c5320
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_ADJACENT_PER_TURN_PRESSURE() const {
    return m_RELIGION_SPREAD_ADJACENT_PER_TURN_PRESSURE;
}

// Linux XP2 RVA 0x28c5350
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_HOLY_CITY_PRESSURE_MULTIPLIER() const {
    return m_RELIGION_SPREAD_HOLY_CITY_PRESSURE_MULTIPLIER;
}

// Linux XP2 RVA 0x28c5360
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_HOLY_SITE_PRESSURE_MULTIPLIER() const {
    return m_RELIGION_SPREAD_HOLY_SITE_PRESSURE_MULTIPLIER;
}

// Linux XP2 RVA 0x28e1170
bool GameCore::Game::GlobalParameters::COMBAT_KEEP_ALL_CITIES_ON_CAPTURE() const {
    return m_COMBAT_KEEP_ALL_CITIES_ON_CAPTURE;
}

// Linux XP2 RVA 0x28e1230
int GameCore::Game::GlobalParameters::WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS() const {
    return m_WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS;
}

// Linux XP2 RVA 0x28e1240
int GameCore::Game::GlobalParameters::WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS() const {
    return m_WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS;
}

// Linux XP2 RVA 0x28e1250
int GameCore::Game::GlobalParameters::WAR_WEARINESS_PER_UNIT_KILLED() const {
    return m_WAR_WEARINESS_PER_UNIT_KILLED;
}

// Linux XP2 RVA 0x28e1260
int GameCore::Game::GlobalParameters::WAR_WEARINESS_PER_WMD_LAUNCHED() const {
    return m_WAR_WEARINESS_PER_WMD_LAUNCHED;
}

// Linux XP2 RVA 0x28e1280
int GameCore::Game::GlobalParameters::WAR_WEARINESS_WARMONGER_BASE() const {
    return m_WAR_WEARINESS_WARMONGER_BASE;
}

// Linux XP2 RVA 0x28e1310
int GameCore::Game::GlobalParameters::COMBAT_PUSHBACK_STRENGTH_MODIFIER() const {
    return m_COMBAT_PUSHBACK_STRENGTH_MODIFIER;
}

// Linux XP2 RVA 0x2921a60
int GameCore::Game::GlobalParameters::COMBAT_GARRISON_MILITIA_MODIFIER() const {
    return m_COMBAT_GARRISON_MILITIA_MODIFIER;
}

// Linux XP2 RVA 0x2921a90
float GameCore::Game::GlobalParameters::COMBAT_STRENGTH_FROM_ENVOYS() const {
    return m_COMBAT_STRENGTH_FROM_ENVOYS;
}

// Linux XP2 RVA 0x2939170
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN() const {
    return m_WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN;
}

// Linux XP2 RVA 0x2939180
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_REQUEST_FOR_MILITARY_AID_GRIEVANCES_MIN() const {
    return m_WORLD_CONGRESS_REQUEST_FOR_MILITARY_AID_GRIEVANCES_MIN;
}

// Linux XP2 RVA 0x2961020
int GameCore::Game::GlobalParameters::ARCHAEOLOGY_SITES_PER_CIV_LAND() const {
    return m_ARCHAEOLOGY_SITES_PER_CIV_LAND;
}

// Linux XP2 RVA 0x2961030
int GameCore::Game::GlobalParameters::ARCHAEOLOGY_SITES_PER_CIV_SEA() const {
    return m_ARCHAEOLOGY_SITES_PER_CIV_SEA;
}

// Linux XP2 RVA 0x29613f0
int GameCore::Game::GlobalParameters::ARCHAEOLOGY_MAX_ERA() const {
    return m_ARCHAEOLOGY_MAX_ERA;
}

// Linux XP2 RVA 0x29744b0
int GameCore::Game::GlobalParameters::CLIMATE_CO2_PERCENT_FROM_UNITS() const {
    return m_CLIMATE_CO2_PERCENT_FROM_UNITS;
}

// Linux XP2 RVA 0x297a960
int GameCore::Game::GlobalParameters::CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA() const {
    return m_CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA;
}

// Linux XP2 RVA 0x297a970
int GameCore::Game::GlobalParameters::CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA() const {
    return m_CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA;
}

// Linux XP2 RVA 0x29880f0
int GameCore::Game::GlobalParameters::DIPLOMACY_DECLARED_FRIENDSHIP_TIME_LIMIT() const {
    return m_DIPLOMACY_DECLARED_FRIENDSHIP_TIME_LIMIT;
}

// Linux XP2 RVA 0x2988770
int GameCore::Game::GlobalParameters::ALLIANCE_POINTS_MULTIPLIER() const {
    return m_ALLIANCE_POINTS_MULTIPLIER;
}

// Linux XP2 RVA 0x2988780
int GameCore::Game::GlobalParameters::ALLIANCE_POINTS_FOR_TRADE() const {
    return m_ALLIANCE_POINTS_FOR_TRADE;
}

// Linux XP2 RVA 0x29887b0
int GameCore::Game::GlobalParameters::ALLIANCE_POINTS_FOR_SOCIETY() const {
    return m_ALLIANCE_POINTS_FOR_SOCIETY;
}

// Linux XP2 RVA 0x29889f0
int GameCore::Game::GlobalParameters::GRIEVANCES_POSSESS_CAPITAL_PER_TURN() const {
    return m_GRIEVANCES_POSSESS_CAPITAL_PER_TURN;
}

// Linux XP2 RVA 0x2988a00
int GameCore::Game::GlobalParameters::GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN() const {
    return m_GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN;
}

// Linux XP2 RVA 0x299d820
int GameCore::Game::GlobalParameters::GOLDEN_AGE_SCORE_BASE_THRESHOLD() const {
    return m_GOLDEN_AGE_SCORE_BASE_THRESHOLD;
}

// Linux XP2 RVA 0x299d830
int GameCore::Game::GlobalParameters::DARK_AGE_SCORE_BASE_THRESHOLD() const {
    return m_DARK_AGE_SCORE_BASE_THRESHOLD;
}

// Linux XP2 RVA 0x299de50
int GameCore::Game::GlobalParameters::NEXT_ERA_TURN_COUNTDOWN() const {
    return m_NEXT_ERA_TURN_COUNTDOWN;
}

// Linux XP2 RVA 0x299ded0
int GameCore::Game::GlobalParameters::COMMEMORATE_BASE_CHOICES_ALLOWED() const {
    return m_COMMEMORATE_BASE_CHOICES_ALLOWED;
}

// Linux XP2 RVA 0x299e3b0
int GameCore::Game::GlobalParameters::COMMEMORATE_OPTIONS_MAX() const {
    return m_COMMEMORATE_OPTIONS_MAX;
}

// Linux XP2 RVA 0x299e3f0
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_TECH() const {
    return m_THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_TECH;
}

// Linux XP2 RVA 0x299e400
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_TECH() const {
    return m_THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_TECH;
}

// Linux XP2 RVA 0x299e410
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_CIVIC() const {
    return m_THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_CIVIC;
}

// Linux XP2 RVA 0x299e420
int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_CIVIC() const {
    return m_THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_CIVIC;
}

// Linux XP2 RVA 0x29aaad0
int GameCore::Game::GlobalParameters::PLOT_CONTAMINATION_DAMAGE_BASE() const {
    return m_PLOT_CONTAMINATION_DAMAGE_BASE;
}

// Linux XP2 RVA 0x2a092c0
int GameCore::Game::GlobalParameters::NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES() const {
    return m_NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES;
}

// Linux XP2 RVA 0x2a133b0
int GameCore::Game::GlobalParameters::RANDOM_EVENT_START_TURN() const {
    return m_RANDOM_EVENT_START_TURN;
}

// Linux XP2 RVA 0x2a179c0
int GameCore::Game::GlobalParameters::RELIGION_PANTHEON_MIN_FAITH() const {
    return m_RELIGION_PANTHEON_MIN_FAITH;
}

// Linux XP2 RVA 0x2a17da0
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_ADJACENT_CITY_DISTANCE() const {
    return m_RELIGION_SPREAD_ADJACENT_CITY_DISTANCE;
}

// Linux XP2 RVA 0x2a5cd20
float GameCore::Game::GlobalParameters::CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE() const {
    return m_CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE;
}

// Linux XP2 RVA 0x2a67790
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_BASELINE_FAVOR_PER_TURN() const {
    return m_WORLD_CONGRESS_BASELINE_FAVOR_PER_TURN;
}

// Linux XP2 RVA 0x2a6c650
int GameCore::Game::GlobalParameters::CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MAXIUMUM_BASE() const {
    return m_CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MAXIUMUM_BASE;
}

// Linux XP2 RVA 0x2a6c660
float GameCore::Game::GlobalParameters::LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER() const {
    return m_LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER;
}

// Linux XP2 RVA 0x2a80f90
int GameCore::Game::GlobalParameters::GOVERNMENT_BASE_ANARCHY_TURNS() const {
    return m_GOVERNMENT_BASE_ANARCHY_TURNS;
}

// Linux XP2 RVA 0x2a81120
int GameCore::Game::GlobalParameters::TOURISM_CULTURE_PER_CITIZEN() const {
    return m_TOURISM_CULTURE_PER_CITIZEN;
}

// Linux XP2 RVA 0x2a81330
int GameCore::Game::GlobalParameters::GOLD_EQUIVALENT_OTHER_YIELDS() const {
    return m_GOLD_EQUIVALENT_OTHER_YIELDS;
}

// Linux XP2 RVA 0x2a81440
int GameCore::Game::GlobalParameters::TOURISM_DIFFERENT_RELIGION_REDUCTION() const {
    return m_TOURISM_DIFFERENT_RELIGION_REDUCTION;
}

// Linux XP2 RVA 0x2a81470
int GameCore::Game::GlobalParameters::TOURISM_TRADE_ROUTE_BONUS() const {
    return m_TOURISM_TRADE_ROUTE_BONUS;
}

// Linux XP2 RVA 0x2a81480
int GameCore::Game::GlobalParameters::TOURISM_OPEN_BORDERS_BONUS() const {
    return m_TOURISM_OPEN_BORDERS_BONUS;
}

// Linux XP2 RVA 0x2a81490
int GameCore::Game::GlobalParameters::TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER() const {
    return m_TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER;
}

// Linux XP2 RVA 0x2a81550
int GameCore::Game::GlobalParameters::TOURISM_TOURISM_TO_MOVE_CITIZEN() const {
    return m_TOURISM_TOURISM_TO_MOVE_CITIZEN;
}

// Linux XP2 RVA 0x2ab6d70
int GameCore::Game::GlobalParameters::DIPLOMACY_EARLIEST_MAJOR_DOW_TURN() const {
    return m_DIPLOMACY_EARLIEST_MAJOR_DOW_TURN;
}

// Linux XP2 RVA 0x2ab6d80
int GameCore::Game::GlobalParameters::DIPLOMACY_DENOUNCE_WAR_DELAY() const {
    return m_DIPLOMACY_DENOUNCE_WAR_DELAY;
}

// Linux XP2 RVA 0x2ab6de0
bool GameCore::Game::GlobalParameters::DIPLOMACY_WAR_LAST_FOREVER() const {
    return m_DIPLOMACY_WAR_LAST_FOREVER;
}

// Linux XP2 RVA 0x2ab6df0
int GameCore::Game::GlobalParameters::DIPLOMACY_WAR_MIN_TURNS() const {
    return m_DIPLOMACY_WAR_MIN_TURNS;
}

// Linux XP2 RVA 0x2ab7340
int GameCore::Game::GlobalParameters::GRIEVANCES_FOR_DENOUNCEMENT() const {
    return m_GRIEVANCES_FOR_DENOUNCEMENT;
}

// Linux XP2 RVA 0x2ab7350
int GameCore::Game::GlobalParameters::DIPLOMACY_RESEARCH_AGREEMENT_BEAKER_PERCENTAGE() const {
    return m_DIPLOMACY_RESEARCH_AGREEMENT_BEAKER_PERCENTAGE;
}

// Linux XP2 RVA 0x2ab7430
int GameCore::Game::GlobalParameters::GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST() const {
    return m_GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST;
}

// Linux XP2 RVA 0x2ab7440
int GameCore::Game::GlobalParameters::WARMONGER_RAZE_PENALTY_PERCENT() const {
    return m_WARMONGER_RAZE_PENALTY_PERCENT;
}

// Linux XP2 RVA 0x2ab7470
int GameCore::Game::GlobalParameters::WARMONGER_CITY_PERCENT_OF_DOW() const {
    return m_WARMONGER_CITY_PERCENT_OF_DOW;
}

// Linux XP2 RVA 0x2ab7760
int GameCore::Game::GlobalParameters::SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT() const {
    return m_SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT;
}

// Linux XP2 RVA 0x2ab7770
int GameCore::Game::GlobalParameters::SHARE_WAR_GRIEVANCES_ALLY() const {
    return m_SHARE_WAR_GRIEVANCES_ALLY;
}

// Linux XP2 RVA 0x2ab7780
int GameCore::Game::GlobalParameters::SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS() const {
    return m_SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS;
}

// Linux XP2 RVA 0x2ab7790
int GameCore::Game::GlobalParameters::GRIEVANCES_SUZERAIN_CITY_STATE_DOW() const {
    return m_GRIEVANCES_SUZERAIN_CITY_STATE_DOW;
}

// Linux XP2 RVA 0x2ab77a0
int GameCore::Game::GlobalParameters::GRIEVANCES_HAVE_ENVOYS_CITY_STATE_DOW() const {
    return m_GRIEVANCES_HAVE_ENVOYS_CITY_STATE_DOW;
}

// Linux XP2 RVA 0x2ab77b0
int GameCore::Game::GlobalParameters::FAVOR_FOR_LIBERATE_PLAYER_CITY() const {
    return m_FAVOR_FOR_LIBERATE_PLAYER_CITY;
}

// Linux XP2 RVA 0x2ab77c0
int GameCore::Game::GlobalParameters::FAVOR_FOR_REVIVE_PLAYER() const {
    return m_FAVOR_FOR_REVIVE_PLAYER;
}

// Linux XP2 RVA 0x2ab7800
int GameCore::Game::GlobalParameters::FAVOR_FOR_LIBERATE_CITY_STATE() const {
    return m_FAVOR_FOR_LIBERATE_CITY_STATE;
}

// Linux XP2 RVA 0x2ab7810
int GameCore::Game::GlobalParameters::WARMONGER_LIBERATE_POINTS() const {
    return m_WARMONGER_LIBERATE_POINTS;
}

// Linux XP2 RVA 0x2ab7850
int GameCore::Game::GlobalParameters::WARMONGER_FINAL_MAJOR_CITY_MULTIPLIER() const {
    return m_WARMONGER_FINAL_MAJOR_CITY_MULTIPLIER;
}

// Linux XP2 RVA 0x2ab7880
int GameCore::Game::GlobalParameters::WARMONGER_STOP_OCCUPYING_REFUND_PERCENT() const {
    return m_WARMONGER_STOP_OCCUPYING_REFUND_PERCENT;
}

// Linux XP2 RVA 0x2ab7ad0
int GameCore::Game::GlobalParameters::WAR_WEARINESS_DECAY_TURN_AT_WAR() const {
    return m_WAR_WEARINESS_DECAY_TURN_AT_WAR;
}

// Linux XP2 RVA 0x2ab7ae0
int GameCore::Game::GlobalParameters::WAR_WEARINESS_DECAY_TURN_AT_PEACE() const {
    return m_WAR_WEARINESS_DECAY_TURN_AT_PEACE;
}

// Linux XP2 RVA 0x2ab7b50
int GameCore::Game::GlobalParameters::WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_AT_WAR_CITY() const {
    return m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_AT_WAR_CITY;
}

// Linux XP2 RVA 0x2ab7bb0
int GameCore::Game::GlobalParameters::WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY() const {
    return m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY;
}

// Linux XP2 RVA 0x2ab7bf0
int GameCore::Game::GlobalParameters::WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_FOUNDED_CITY() const {
    return m_WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_FOUNDED_CITY;
}

// Linux XP2 RVA 0x2ab88c0
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_ALLIANCE_FAVOR_PER_TURN() const {
    return m_WORLD_CONGRESS_ALLIANCE_FAVOR_PER_TURN;
}

// Linux XP2 RVA 0x2ab88e0
int GameCore::Game::GlobalParameters::GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE() const {
    return m_GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE;
}

// Linux XP2 RVA 0x2ab8ab0
int GameCore::Game::GlobalParameters::WARMONGER_REDUCTION_IF_DENOUNCED() const {
    return m_WARMONGER_REDUCTION_IF_DENOUNCED;
}

// Linux XP2 RVA 0x2ab8ac0
int GameCore::Game::GlobalParameters::WARMONGER_REDUCTION_IF_AT_WAR() const {
    return m_WARMONGER_REDUCTION_IF_AT_WAR;
}

// Linux XP2 RVA 0x2adcd80
int GameCore::Game::GlobalParameters::DIPLOMACY_MAXIMUM_LOPSIDED_DEAL_MODIFIER() const {
    return m_DIPLOMACY_MAXIMUM_LOPSIDED_DEAL_MODIFIER;
}

// Linux XP2 RVA 0x2ae4710
int GameCore::Game::GlobalParameters::RELIGION_HEALING_MULTIPLIER() const {
    return m_RELIGION_HEALING_MULTIPLIER;
}

// Linux XP2 RVA 0x2af4df0
int GameCore::Game::GlobalParameters::ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER() const {
    return m_ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER;
}

// Linux XP2 RVA 0x2b07d30
int GameCore::Game::GlobalParameters::EXPERIENCE_ACTIVATE_GOODY_HUT() const {
    return m_EXPERIENCE_ACTIVATE_GOODY_HUT;
}

// Linux XP2 RVA 0x2b0d570
int GameCore::Game::GlobalParameters::MAX_GOVERNOR_APPOINTMENTS() const {
    return m_MAX_GOVERNOR_APPOINTMENTS;
}

// Linux XP2 RVA 0x2b0db20
int GameCore::Game::GlobalParameters::GOVERNOR_BASE_TURNS_TO_ESTABLISH() const {
    return m_GOVERNOR_BASE_TURNS_TO_ESTABLISH;
}

// Linux XP2 RVA 0x2b14700
float GameCore::Game::GlobalParameters::FAITH_PER_UNUSED_GREAT_PERSON_POINT() const {
    return m_FAITH_PER_UNUSED_GREAT_PERSON_POINT;
}

// Linux XP2 RVA 0x2b14710
int GameCore::Game::GlobalParameters::YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM() const {
    return m_YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM;
}

// Linux XP2 RVA 0x2b25860
int GameCore::Game::GlobalParameters::LEVY_MILITARY_PERCENT_OF_UNIT_PURCHASE_COST() const {
    return m_LEVY_MILITARY_PERCENT_OF_UNIT_PURCHASE_COST;
}

// Linux XP2 RVA 0x2b25ad0
int GameCore::Game::GlobalParameters::INFLUENCE_TOKENS_FREE_FOR_FIRST_PLAYER_MEET() const {
    return m_INFLUENCE_TOKENS_FREE_FOR_FIRST_PLAYER_MEET;
}

// Linux XP2 RVA 0x2b25cb0
int GameCore::Game::GlobalParameters::INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN() const {
    return m_INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN;
}

// Linux XP2 RVA 0x2b34c80
int GameCore::Game::GlobalParameters::AGENDAS_MAJOR_CIV_RANDOM_AGENDAS() const {
    return m_AGENDAS_MAJOR_CIV_RANDOM_AGENDAS;
}

// Linux XP2 RVA 0x2b34c90
int GameCore::Game::GlobalParameters::AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS() const {
    return m_AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS;
}

// Linux XP2 RVA 0x2b536e0
int GameCore::Game::GlobalParameters::DIPLOMACY_FIRST_MEET_HOSPITALITY_DISTANCE() const {
    return m_DIPLOMACY_FIRST_MEET_HOSPITALITY_DISTANCE;
}

// Linux XP2 RVA 0x2b624a0
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_RANGE_COMBAT_VICTORY() const {
    return m_RELIGION_SPREAD_RANGE_COMBAT_VICTORY;
}

// Linux XP2 RVA 0x2b625e0
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_COMBAT_VICTORY() const {
    return m_RELIGION_SPREAD_COMBAT_VICTORY;
}

// Linux XP2 RVA 0x2b625f0
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_RANGE_UNIT_CAPTURE() const {
    return m_RELIGION_SPREAD_RANGE_UNIT_CAPTURE;
}

// Linux XP2 RVA 0x2b62600
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_UNIT_CAPTURE() const {
    return m_RELIGION_SPREAD_UNIT_CAPTURE;
}

// Linux XP2 RVA 0x2b85400
int GameCore::Game::GlobalParameters::COMBAT_MINIMUM_CITY_STRIKE_STRENGTH() const {
    return m_COMBAT_MINIMUM_CITY_STRIKE_STRENGTH;
}

// Linux XP2 RVA 0x2b85660
int GameCore::Game::GlobalParameters::SCIENCE_VICTORY_POINTS_REQUIRED() const {
    return m_SCIENCE_VICTORY_POINTS_REQUIRED;
}

// Linux XP2 RVA 0x2b985a0
int GameCore::Game::GlobalParameters::TRADE_ROUTE_BASE_RANGE() const {
    return m_TRADE_ROUTE_BASE_RANGE;
}

// Linux XP2 RVA 0x2b985b0
int GameCore::Game::GlobalParameters::TRADE_ROUTE_LAND_RANGE_REFUEL() const {
    return m_TRADE_ROUTE_LAND_RANGE_REFUEL;
}

// Linux XP2 RVA 0x2b985c0
int GameCore::Game::GlobalParameters::TRADE_ROUTE_WATER_RANGE_REFUEL() const {
    return m_TRADE_ROUTE_WATER_RANGE_REFUEL;
}

// Linux XP2 RVA 0x2b985d0
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_TRADE_PARTNER_FAVOR_PER_TURN() const {
    return m_WORLD_CONGRESS_TRADE_PARTNER_FAVOR_PER_TURN;
}

// Linux XP2 RVA 0x2b985e0
int GameCore::Game::GlobalParameters::TRADING_POST_GOLD_IN_FOREIGN_CITY() const {
    return m_TRADING_POST_GOLD_IN_FOREIGN_CITY;
}

// Linux XP2 RVA 0x2b985f0
int GameCore::Game::GlobalParameters::TRADING_POST_GOLD_IN_OWN_CITY() const {
    return m_TRADING_POST_GOLD_IN_OWN_CITY;
}

// Linux XP2 RVA 0x2b9c890
int GameCore::Game::GlobalParameters::NATIONAL_PARK_GOLD_YIELD_PER_TOURISM() const {
    return m_NATIONAL_PARK_GOLD_YIELD_PER_TOURISM;
}

// Linux XP2 RVA 0x2b9c980
int GameCore::Game::GlobalParameters::GOLD_INTEREST_MAX_PER_TURN() const {
    return m_GOLD_INTEREST_MAX_PER_TURN;
}

// Linux XP2 RVA 0x2b9ca20
int GameCore::Game::GlobalParameters::GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE() const {
    return m_GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE;
}

// Linux XP2 RVA 0x2b9ca30
int GameCore::Game::GlobalParameters::GOLD_NEGATIVE_BALANCE_SUBSEQUENT_AMENITY_LOSS() const {
    return m_GOLD_NEGATIVE_BALANCE_SUBSEQUENT_AMENITY_LOSS;
}

// Linux XP2 RVA 0x2b9ca40
int GameCore::Game::GlobalParameters::GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE() const {
    return m_GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE;
}

// Linux XP2 RVA 0x2b9ca50
int GameCore::Game::GlobalParameters::GOLD_NEGATIVE_BALANCE_SUBSEQUENT_DISBAND_UNIT() const {
    return m_GOLD_NEGATIVE_BALANCE_SUBSEQUENT_DISBAND_UNIT;
}

// Linux XP2 RVA 0x2baaa50
bool GameCore::Game::GlobalParameters::UNLOCK_EMBARKATION() const {
    return m_UNLOCK_EMBARKATION;
}

// Linux XP2 RVA 0x2bab2e0
int GameCore::Game::GlobalParameters::UNIT_MAX_STR_REDUCTION_INSUFFICIENT_RESOURCES() const {
    return m_UNIT_MAX_STR_REDUCTION_INSUFFICIENT_RESOURCES;
}

// Linux XP2 RVA 0x2bcad50
int GameCore::Game::GlobalParameters::CITY_MOVEMENT_COST() const {
    return m_CITY_MOVEMENT_COST;
}

// Linux XP2 RVA 0x2bcadb0
int GameCore::Game::GlobalParameters::OCEAN_MIN_WATER_SIZE() const {
    return m_OCEAN_MIN_WATER_SIZE;
}

// Linux XP2 RVA 0x2bcd3d0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT() const {
    return m_STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT;
}

// Linux XP2 RVA 0x2bcd3e0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE() const {
    return m_STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE;
}

// Linux XP2 RVA 0x2bcd3f0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT() const {
    return m_STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT;
}

// Linux XP2 RVA 0x2bcd400
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING() const {
    return m_STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING;
}

// Linux XP2 RVA 0x2bcd410
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_HEALING() const {
    return m_STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_HEALING;
}

// Linux XP2 RVA 0x2be20d0
int GameCore::Game::GlobalParameters::COMBAT_MAX_EXTRA_DAMAGE() const {
    return m_COMBAT_MAX_EXTRA_DAMAGE;
}

// Linux XP2 RVA 0x2be2120
int GameCore::Game::GlobalParameters::COMBAT_MINIMUM_DAMAGE() const {
    return m_COMBAT_MINIMUM_DAMAGE;
}

// Linux XP2 RVA 0x2be2130
int GameCore::Game::GlobalParameters::COMBAT_BASE_DAMAGE() const {
    return m_COMBAT_BASE_DAMAGE;
}

// Linux XP2 RVA 0x2be2140
int GameCore::Game::GlobalParameters::COMBAT_POWER_DAMPENER() const {
    return m_COMBAT_POWER_DAMPENER;
}

// Linux XP2 RVA 0x2be2150
int GameCore::Game::GlobalParameters::COMBAT_MIN_CIVILIAN_DAMAGE_PERCENT() const {
    return m_COMBAT_MIN_CIVILIAN_DAMAGE_PERCENT;
}

// Linux XP2 RVA 0x2be2190
int GameCore::Game::GlobalParameters::COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD() const {
    return m_COMBAT_DEFENSE_DAMAGE_PERCENT_BOMBARD;
}

// Linux XP2 RVA 0x2be21a0
int GameCore::Game::GlobalParameters::COMBAT_DEFENSE_DAMAGE_PERCENT_MELEE() const {
    return m_COMBAT_DEFENSE_DAMAGE_PERCENT_MELEE;
}

// Linux XP2 RVA 0x2be21b0
int GameCore::Game::GlobalParameters::COMBAT_DEFENSE_DAMAGE_PERCENT_RANGED() const {
    return m_COMBAT_DEFENSE_DAMAGE_PERCENT_RANGED;
}

// Linux XP2 RVA 0x2be21d0
int GameCore::Game::GlobalParameters::EXPERIENCE_MAX_BARB_LEVEL() const {
    return m_EXPERIENCE_MAX_BARB_LEVEL;
}

// Linux XP2 RVA 0x2be21e0
int GameCore::Game::GlobalParameters::EXPERIENCE_BARB_SOFT_CAP() const {
    return m_EXPERIENCE_BARB_SOFT_CAP;
}

// Linux XP2 RVA 0x2be21f0
int GameCore::Game::GlobalParameters::EXPERIENCE_DISTRICT_VS_UNIT() const {
    return m_EXPERIENCE_DISTRICT_VS_UNIT;
}

// Linux XP2 RVA 0x2be2200
int GameCore::Game::GlobalParameters::EXPERIENCE_CITY_CAPTURED() const {
    return m_EXPERIENCE_CITY_CAPTURED;
}

// Linux XP2 RVA 0x2be2210
int GameCore::Game::GlobalParameters::EXPERIENCE_UNIT_VS_DISTRICT_NOT_CITY_CAPTURED() const {
    return m_EXPERIENCE_UNIT_VS_DISTRICT_NOT_CITY_CAPTURED;
}

// Linux XP2 RVA 0x2be2220
int GameCore::Game::GlobalParameters::EXPERIENCE_NOT_COMBAT_RANGED() const {
    return m_EXPERIENCE_NOT_COMBAT_RANGED;
}

// Linux XP2 RVA 0x2be2230
int GameCore::Game::GlobalParameters::EXPERIENCE_KILL_BONUS() const {
    return m_EXPERIENCE_KILL_BONUS;
}

// Linux XP2 RVA 0x2be2240
int GameCore::Game::GlobalParameters::EXPERIENCE_COMBAT_RANGED() const {
    return m_EXPERIENCE_COMBAT_RANGED;
}

// Linux XP2 RVA 0x2be2250
int GameCore::Game::GlobalParameters::EXPERIENCE_COMBAT_ATTACKER_BONUS() const {
    return m_EXPERIENCE_COMBAT_ATTACKER_BONUS;
}

// Linux XP2 RVA 0x2be2260
int GameCore::Game::GlobalParameters::EXPERIENCE_MAXIMUM_ONE_COMBAT() const {
    return m_EXPERIENCE_MAXIMUM_ONE_COMBAT;
}

// Linux XP2 RVA 0x2be22f0
int GameCore::Game::GlobalParameters::COMBAT_RIVER_DEFENSE() const {
    return m_COMBAT_RIVER_DEFENSE;
}

// Linux XP2 RVA 0x2be2300
int GameCore::Game::GlobalParameters::COMBAT_RELIGIOUS_FOLLOWING_CITY_TILE() const {
    return m_COMBAT_RELIGIOUS_FOLLOWING_CITY_TILE;
}

// Linux XP2 RVA 0x2be2310
int GameCore::Game::GlobalParameters::COMBAT_RELIGIOUS_HOLY_CITY_TILE() const {
    return m_COMBAT_RELIGIOUS_HOLY_CITY_TILE;
}

// Linux XP2 RVA 0x2be2320
int GameCore::Game::GlobalParameters::FORTIFY_BONUS_PER_TURN() const {
    return m_FORTIFY_BONUS_PER_TURN;
}

// Linux XP2 RVA 0x2be2340
int GameCore::Game::GlobalParameters::COMBAT_FLANKING_BONUS_MODIFIER() const {
    return m_COMBAT_FLANKING_BONUS_MODIFIER;
}

// Linux XP2 RVA 0x2be2360
int GameCore::Game::GlobalParameters::COMBAT_SUPPORT_BONUS_MODIFIER() const {
    return m_COMBAT_SUPPORT_BONUS_MODIFIER;
}

// Linux XP2 RVA 0x2be2380
int GameCore::Game::GlobalParameters::COMBAT_AIR_SUPPORT_BONUS_MODIFIER() const {
    return m_COMBAT_AIR_SUPPORT_BONUS_MODIFIER;
}

// Linux XP2 RVA 0x2be2390
int GameCore::Game::GlobalParameters::COMBAT_ANTI_AIR_SUPPORT_BONUS_MODIFIER() const {
    return m_COMBAT_ANTI_AIR_SUPPORT_BONUS_MODIFIER;
}

// Linux XP2 RVA 0x2be23b0
int GameCore::Game::GlobalParameters::COMBAT_POPULATION_PER_STRENGTH() const {
    return m_COMBAT_POPULATION_PER_STRENGTH;
}

// Linux XP2 RVA 0x2be23c0
int GameCore::Game::GlobalParameters::COMBAT_AMPHIBIOUS_ATTACK_PENALTY() const {
    return m_COMBAT_AMPHIBIOUS_ATTACK_PENALTY;
}

// Linux XP2 RVA 0x2be2450
int GameCore::Game::GlobalParameters::COMBAT_RANGED_VS_DISTRICT_STRENGTH_MODIFIER() const {
    return m_COMBAT_RANGED_VS_DISTRICT_STRENGTH_MODIFIER;
}

// Linux XP2 RVA 0x2be2460
int GameCore::Game::GlobalParameters::COMBAT_WOUNDED_DISTRICT_DAMAGE_MULTIPLIER() const {
    return m_COMBAT_WOUNDED_DISTRICT_DAMAGE_MULTIPLIER;
}

// Linux XP2 RVA 0x2be2490
int GameCore::Game::GlobalParameters::COMBAT_MIN_HEALTH_PERCENT_TO_ADVANCED_AIR_PILLAGE() const {
    return m_COMBAT_MIN_HEALTH_PERCENT_TO_ADVANCED_AIR_PILLAGE;
}

// Linux XP2 RVA 0x2be24a0
int GameCore::Game::GlobalParameters::COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE() const {
    return m_COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE;
}

// Linux XP2 RVA 0x2be24b0
int GameCore::Game::GlobalParameters::COMBAT_BASE_CAPTURE_STRENGTH_DIFFERENCE() const {
    return m_COMBAT_BASE_CAPTURE_STRENGTH_DIFFERENCE;
}

// Linux XP2 RVA 0x2be2570
int GameCore::Game::GlobalParameters::COASTAL_RAID_ADVANCED_MOVEMENT_COST() const {
    return m_COASTAL_RAID_ADVANCED_MOVEMENT_COST;
}

// Linux XP2 RVA 0x2be2580
int GameCore::Game::GlobalParameters::PILLAGE_ADVANCED_MOVEMENT_COST() const {
    return m_PILLAGE_ADVANCED_MOVEMENT_COST;
}

// Linux XP2 RVA 0x2be2590
int GameCore::Game::GlobalParameters::PILLAGE_MOVEMENT_COST() const {
    return m_PILLAGE_MOVEMENT_COST;
}

// Linux XP2 RVA 0x2be2b40
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_MAX_TIME_BETWEEN_MEETINGS() const {
    return m_WORLD_CONGRESS_MAX_TIME_BETWEEN_MEETINGS;
}

// Linux XP2 RVA 0x2be2b50
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS() const {
    return m_WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS;
}

// Linux XP2 RVA 0x2be57e0
int GameCore::Game::GlobalParameters::LUXURY_HAPPINESS_MINIMUM() const {
    return m_LUXURY_HAPPINESS_MINIMUM;
}

// Linux XP2 RVA 0x2be57f0
int GameCore::Game::GlobalParameters::LUXURY_HAPPINESS_LOSS_PER_ERA() const {
    return m_LUXURY_HAPPINESS_LOSS_PER_ERA;
}

// Linux XP2 RVA 0x2be5800
int GameCore::Game::GlobalParameters::CITY_POP_PER_AMENITY() const {
    return m_CITY_POP_PER_AMENITY;
}

// Linux XP2 RVA 0x2be5810
int GameCore::Game::GlobalParameters::CITY_AMENITIES_FOR_FREE() const {
    return m_CITY_AMENITIES_FOR_FREE;
}

// Linux XP2 RVA 0x2be5820
int GameCore::Game::GlobalParameters::CITY_GROWTH_THRESHOLD() const {
    return m_CITY_GROWTH_THRESHOLD;
}

// Linux XP2 RVA 0x2be5830
int GameCore::Game::GlobalParameters::CITY_GROWTH_MULTIPLIER() const {
    return m_CITY_GROWTH_MULTIPLIER;
}

// Linux XP2 RVA 0x2be5840
float GameCore::Game::GlobalParameters::CITY_GROWTH_EXPONENT() const {
    return m_CITY_GROWTH_EXPONENT;
}

// Linux XP2 RVA 0x2be5850
int GameCore::Game::GlobalParameters::CITY_FOOD_CONSUMPTION_PER_POPULATION() const {
    return m_CITY_FOOD_CONSUMPTION_PER_POPULATION;
}

// Linux XP2 RVA 0x2be5860
int GameCore::Game::GlobalParameters::CITY_HOUSING_LEFT_ZERO_GROWTH() const {
    return m_CITY_HOUSING_LEFT_ZERO_GROWTH;
}

// Linux XP2 RVA 0x2be5870
int GameCore::Game::GlobalParameters::CITY_HOUSING_LEFT_25PCT_GROWTH() const {
    return m_CITY_HOUSING_LEFT_25PCT_GROWTH;
}

// Linux XP2 RVA 0x2be5880
int GameCore::Game::GlobalParameters::CITY_HOUSING_LEFT_50PCT_GROWTH() const {
    return m_CITY_HOUSING_LEFT_50PCT_GROWTH;
}

// Linux XP2 RVA 0x2be5950
int GameCore::Game::GlobalParameters::GOLD_PURCHASE_MULTIPLIER() const {
    return m_GOLD_PURCHASE_MULTIPLIER;
}

// Linux XP2 RVA 0x2be5960
int GameCore::Game::GlobalParameters::HARVEST_IMPROVED_DEGRADATION() const {
    return m_HARVEST_IMPROVED_DEGRADATION;
}

// Linux XP2 RVA 0x2be5970
int GameCore::Game::GlobalParameters::HARVEST_PILLAGED_DEGRADATION() const {
    return m_HARVEST_PILLAGED_DEGRADATION;
}

// Linux XP2 RVA 0x2be5c40
int GameCore::Game::GlobalParameters::EMERGENCY_GOLD_PER_MEMBER_PER_ERA() const {
    return m_EMERGENCY_GOLD_PER_MEMBER_PER_ERA;
}

// Linux XP2 RVA 0x2be5c50
int GameCore::Game::GlobalParameters::EMERGENCY_FAVOR() const {
    return m_EMERGENCY_FAVOR;
}

// Linux XP2 RVA 0x2bea150
int GameCore::Game::GlobalParameters::ESPIONAGE_MISSION_LENGTH_REDUCTION_CULTURAL_DOMINANCE() const {
    return m_ESPIONAGE_MISSION_LENGTH_REDUCTION_CULTURAL_DOMINANCE;
}

// Linux XP2 RVA 0x2bea340
int GameCore::Game::GlobalParameters::ESPIONAGE_MAX_LEVEL() const {
    return m_ESPIONAGE_MAX_LEVEL;
}

// Linux XP2 RVA 0x2bea370
int GameCore::Game::GlobalParameters::ESPIONAGE_BONUS_GAIN_SOURCES() const {
    return m_ESPIONAGE_BONUS_GAIN_SOURCES;
}

// Linux XP2 RVA 0x2beef80
int GameCore::Game::GlobalParameters::MOVEMENT_RIVER_COST() const {
    return m_MOVEMENT_RIVER_COST;
}

// Linux XP2 RVA 0x2beef90
int GameCore::Game::GlobalParameters::MOVEMENT_PORTAL_COST() const {
    return m_MOVEMENT_PORTAL_COST;
}

// Linux XP2 RVA 0x2beefc0
int GameCore::Game::GlobalParameters::MOVEMENT_EMBARK_COST() const {
    return m_MOVEMENT_EMBARK_COST;
}

// Linux XP2 RVA 0x2bf1e90
bool GameCore::Game::GlobalParameters::COMBAT_RAZE_ANY_CITY() const {
    return m_COMBAT_RAZE_ANY_CITY;
}

// Linux XP2 RVA 0x2bf3c60
int GameCore::Game::GlobalParameters::TOURISM_BOMB_WONDER_ADDITIONAL() const {
    return m_TOURISM_BOMB_WONDER_ADDITIONAL;
}

// Linux XP2 RVA 0x2bf3cb0
int GameCore::Game::GlobalParameters::ROCK_BAND_MAX_LEVEL() const {
    return m_ROCK_BAND_MAX_LEVEL;
}

// Linux XP2 RVA 0x2bf3da0
int GameCore::Game::GlobalParameters::ROCK_BAND_MAX_PROMOTIONS() const {
    return m_ROCK_BAND_MAX_PROMOTIONS;
}

// Linux XP2 RVA 0x2bf5440
int GameCore::Game::GlobalParameters::UPGRADE_BASE_COST() const {
    return m_UPGRADE_BASE_COST;
}

// Linux XP2 RVA 0x2bf5450
int GameCore::Game::GlobalParameters::UPGRADE_NET_PRODUCTION_PERCENT_COST() const {
    return m_UPGRADE_NET_PRODUCTION_PERCENT_COST;
}

// Linux XP2 RVA 0x2bf5470
int GameCore::Game::GlobalParameters::UPGRADE_MINIMUM_COST() const {
    return m_UPGRADE_MINIMUM_COST;
}

// Linux XP2 RVA 0x2bf5490
int GameCore::Game::GlobalParameters::UPGRADE_MINIMUM_COST_LEVY() const {
    return m_UPGRADE_MINIMUM_COST_LEVY;
}

// Linux XP2 RVA 0x2bf55c0
int GameCore::Game::GlobalParameters::COMBAT_HEAL_NAVAL_FRIENDLY() const {
    return m_COMBAT_HEAL_NAVAL_FRIENDLY;
}

// Linux XP2 RVA 0x2bf55e0
int GameCore::Game::GlobalParameters::COMBAT_HEAL_NAVAL_ENEMY() const {
    return m_COMBAT_HEAL_NAVAL_ENEMY;
}

// Linux XP2 RVA 0x2bf5600
int GameCore::Game::GlobalParameters::COMBAT_HEAL_NAVAL_NEUTRAL() const {
    return m_COMBAT_HEAL_NAVAL_NEUTRAL;
}

// Linux XP2 RVA 0x2bf5680
int GameCore::Game::GlobalParameters::COMBAT_HEAL_LAND_FRIENDLY() const {
    return m_COMBAT_HEAL_LAND_FRIENDLY;
}

// Linux XP2 RVA 0x2bf5690
int GameCore::Game::GlobalParameters::COMBAT_HEAL_LAND_ENEMY() const {
    return m_COMBAT_HEAL_LAND_ENEMY;
}

// Linux XP2 RVA 0x2bf56a0
int GameCore::Game::GlobalParameters::COMBAT_HEAL_LAND_NEUTRAL() const {
    return m_COMBAT_HEAL_LAND_NEUTRAL;
}

// Linux XP2 RVA 0x2bf6a70
int GameCore::Game::GlobalParameters::YIELD_FOOD_CITY_TERRAIN_REPLACE() const {
    return m_YIELD_FOOD_CITY_TERRAIN_REPLACE;
}

// Linux XP2 RVA 0x2bf6a80
int GameCore::Game::GlobalParameters::YIELD_PRODUCTION_CITY_TERRAIN_REPLACE() const {
    return m_YIELD_PRODUCTION_CITY_TERRAIN_REPLACE;
}

// Linux XP2 RVA 0x2bf6b90
int GameCore::Game::GlobalParameters::DROUGHT_FOOD_LOSS_PER_TILE() const {
    return m_DROUGHT_FOOD_LOSS_PER_TILE;
}

// Linux XP2 RVA 0x2c0d070
int GameCore::Game::GlobalParameters::TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS() const {
    return m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS;
}

// Linux XP2 RVA 0x2c0d080
int GameCore::Game::GlobalParameters::TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE() const {
    return m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE;
}

// Linux XP2 RVA 0x2c0d090
int GameCore::Game::GlobalParameters::TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE() const {
    return m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE;
}

// Linux XP2 RVA 0x2c0d0a0
int GameCore::Game::GlobalParameters::TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE() const {
    return m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE;
}

// Linux XP2 RVA 0x2c0d510
int GameCore::Game::GlobalParameters::TRADE_ROUTE_TURN_DURATION_BASE() const {
    return m_TRADE_ROUTE_TURN_DURATION_BASE;
}

// Linux XP2 RVA 0x2c0d720
float GameCore::Game::GlobalParameters::TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO() const {
    return m_TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO;
}

// Linux XP2 RVA 0x2c0d790
int GameCore::Game::GlobalParameters::TRADE_ROUTE_GOLD_CULTURAL_DOMINANCE() const {
    return m_TRADE_ROUTE_GOLD_CULTURAL_DOMINANCE;
}

// Linux XP2 RVA 0x2c0d7b0
float GameCore::Game::GlobalParameters::RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_ORIGIN() const {
    return m_RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_ORIGIN;
}

// Linux XP2 RVA 0x2c0d7d0
float GameCore::Game::GlobalParameters::RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_DESTINATION() const {
    return m_RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_DESTINATION;
}

// Linux XP2 RVA 0x2c10cf0
bool GameCore::Game::GlobalParameters::TRADE_ROUTE_PLACES_ROADS() const {
    return m_TRADE_ROUTE_PLACES_ROADS;
}

// Linux XP2 RVA 0x2c19280
int GameCore::Game::GlobalParameters::EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER() const {
    return m_EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER;
}

// Linux XP2 RVA 0x2c1c170
int GameCore::Game::GlobalParameters::FORTIFY_TURN_MAX() const {
    return m_FORTIFY_TURN_MAX;
}

// Linux XP2 RVA 0x2c2c370
int GameCore::Game::GlobalParameters::MOVEMENT_WHILE_EMBARKED_BASE() const {
    return m_MOVEMENT_WHILE_EMBARKED_BASE;
}

// Linux XP2 RVA 0x2c2c480
int GameCore::Game::GlobalParameters::COMBAT_MAX_NUM_ATTACKS() const {
    return m_COMBAT_MAX_NUM_ATTACKS;
}

// Linux XP2 RVA 0x2c2c500
int GameCore::Game::GlobalParameters::COMBAT_CORPS_ANTIAIR_STRENGTH_MODIFIER() const {
    return m_COMBAT_CORPS_ANTIAIR_STRENGTH_MODIFIER;
}

// Linux XP2 RVA 0x2c2c510
int GameCore::Game::GlobalParameters::COMBAT_ARMY_ANTIAIR_STRENGTH_MODIFIER() const {
    return m_COMBAT_ARMY_ANTIAIR_STRENGTH_MODIFIER;
}

// Linux XP2 RVA 0x2c48080
int GameCore::Game::GlobalParameters::EXPERIENCE_REVEAL_NATURAL_WONDER() const {
    return m_EXPERIENCE_REVEAL_NATURAL_WONDER;
}

// Linux XP2 RVA 0x2c4eff0
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_INITIAL_ERA() const {
    return m_WORLD_CONGRESS_INITIAL_ERA;
}

// Linux XP2 RVA 0x2c4f040
int GameCore::Game::GlobalParameters::WORLD_CONGRESS_SUZERAIN_FAVOR_PER_TURN() const {
    return m_WORLD_CONGRESS_SUZERAIN_FAVOR_PER_TURN;
}

// Linux XP2 RVA 0x2c4f050
int GameCore::Game::GlobalParameters::FAVOR_GRIEVANCES_START() const {
    return m_FAVOR_GRIEVANCES_START;
}

// Linux XP2 RVA 0x2c4f060
int GameCore::Game::GlobalParameters::FAVOR_GRIEVANCES_DIVISOR() const {
    return m_FAVOR_GRIEVANCES_DIVISOR;
}

// Linux XP2 RVA 0x2c4f070
int GameCore::Game::GlobalParameters::FAVOR_GRIEVANCES_MINIMUM() const {
    return m_FAVOR_GRIEVANCES_MINIMUM;
}

// Linux XP2 RVA 0x2c4f080
int GameCore::Game::GlobalParameters::FAVOR_GRIEVANCES_MAXIMUM() const {
    return m_FAVOR_GRIEVANCES_MAXIMUM;
}

// Linux XP2 RVA 0x2c4f090
int GameCore::Game::GlobalParameters::FAVOR_CO2_DIVISOR() const {
    return m_FAVOR_CO2_DIVISOR;
}

// Linux XP2 RVA 0x2c4f0a0
int GameCore::Game::GlobalParameters::FAVOR_CO2_MINIMUM() const {
    return m_FAVOR_CO2_MINIMUM;
}

// Linux XP2 RVA 0x2c4f0b0
int GameCore::Game::GlobalParameters::FAVOR_CO2_MAXIMUM() const {
    return m_FAVOR_CO2_MAXIMUM;
}

// Linux XP2 RVA 0x2c4f0c0
int GameCore::Game::GlobalParameters::FAVOR_PER_OWNED_ORIGINAL_CAPITAL() const {
    return m_FAVOR_PER_OWNED_ORIGINAL_CAPITAL;
}

// Linux XP2 RVA 0x2c76230
int GameCore::Game::GlobalParameters::DIPLOMACY_SIGNIFICANTLY_LOPSIDED_DEAL() const {
    return m_DIPLOMACY_SIGNIFICANTLY_LOPSIDED_DEAL;
}

// Linux XP2 RVA 0x2d027c0
int GameCore::Game::GlobalParameters::LAKE_MAX_AREA_SIZE() const {
    return m_LAKE_MAX_AREA_SIZE;
}

// Linux XP2 RVA 0x2d12e10
int GameCore::Game::GlobalParameters::BONUS_RESOURCE_FERTILITY() const {
    return m_BONUS_RESOURCE_FERTILITY;
}

// Linux XP2 RVA 0x2d12e20
int GameCore::Game::GlobalParameters::COAST_FERTILITY() const {
    return m_COAST_FERTILITY;
}

// Linux XP2 RVA 0x2d12e30
int GameCore::Game::GlobalParameters::FRESH_WATER_FERTILITY() const {
    return m_FRESH_WATER_FERTILITY;
}

// Linux XP2 RVA 0x2d12e40
int GameCore::Game::GlobalParameters::LUXURY_RESOURCE_FERTILITY() const {
    return m_LUXURY_RESOURCE_FERTILITY;
}

// Linux XP2 RVA 0x2d12e50
int GameCore::Game::GlobalParameters::MOUNTAIN_ADJACENT_FERTILITY() const {
    return m_MOUNTAIN_ADJACENT_FERTILITY;
}

// Linux XP2 RVA 0x2d12e60
int GameCore::Game::GlobalParameters::NATURAL_WONDER_ADJACENT_FERTILITY() const {
    return m_NATURAL_WONDER_ADJACENT_FERTILITY;
}

// Linux XP2 RVA 0x2d12e70
int GameCore::Game::GlobalParameters::RIVER_FERTILITY() const {
    return m_RIVER_FERTILITY;
}

// Linux XP2 RVA 0x2d12e80
int GameCore::Game::GlobalParameters::SNOW_ICE_FERTILITY() const {
    return m_SNOW_ICE_FERTILITY;
}

// Linux XP2 RVA 0x2d12e90
int GameCore::Game::GlobalParameters::TUNDRA_FERTILITY_MODIFIER() const {
    return m_TUNDRA_FERTILITY_MODIFIER;
}

// Linux XP2 RVA 0x2d12ea0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_FERTILITY() const {
    return m_STRATEGIC_RESOURCE_FERTILITY;
}

// Linux XP2 RVA 0x2d12eb0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_ADDITIONAL() const {
    return m_STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_ADDITIONAL;
}

// Linux XP2 RVA 0x2d12ec0
int GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_RANGE() const {
    return m_STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_RANGE;
}

// Linux XP2 RVA 0x2d130e0
int GameCore::Game::GlobalParameters::START_DISTANCE_MAJOR_CIVILIZATION() const {
    return m_START_DISTANCE_MAJOR_CIVILIZATION;
}

// Linux XP2 RVA 0x2d13190
int GameCore::Game::GlobalParameters::START_DISTANCE_FERTILITY_EXCLUSION_ZONE() const {
    return m_START_DISTANCE_FERTILITY_EXCLUSION_ZONE;
}

// Linux XP2 RVA 0x2d19cd0
float GameCore::Game::GlobalParameters::AVOID_FEATURE_MAX_MULTIPLIER() const {
    return m_AVOID_FEATURE_MAX_MULTIPLIER;
}

// Linux XP2 RVA 0x2d19ce0
int GameCore::Game::GlobalParameters::AVOID_FEATURE_MAX_THRESHOLD() const {
    return m_AVOID_FEATURE_MAX_THRESHOLD;
}

// Linux XP2 RVA 0x2d8ce60
int GameCore::Game::GlobalParameters::UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME() const {
    return m_UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME;
}

// Linux XP2 RVA 0x2d8de40
int GameCore::Game::GlobalParameters::PARADROP_SHORT_RANGE() const {
    return m_PARADROP_SHORT_RANGE;
}

// Linux XP2 RVA 0x2d8de50
int GameCore::Game::GlobalParameters::PARADROP_LONG_RANGE() const {
    return m_PARADROP_LONG_RANGE;
}

// Linux XP2 RVA 0x2d9f000
int GameCore::Game::GlobalParameters::RELIGION_INITIAL_BELIEFS() const {
    return m_RELIGION_INITIAL_BELIEFS;
}

// Linux XP2 RVA 0x2da8aa0
int GameCore::Game::GlobalParameters::COMBAT_HEAL_RELIGIOUS_CHARGE() const {
    return m_COMBAT_HEAL_RELIGIOUS_CHARGE;
}

// Linux XP2 RVA 0x2dadad0
int GameCore::Game::GlobalParameters::RELIGION_SPREAD_STRENGTH_MULTIPLIER() const {
    return m_RELIGION_SPREAD_STRENGTH_MULTIPLIER;
}

// Linux XP2 RVA 0x2dd94a0
int GameCore::Game::GlobalParameters::RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST() const {
    return m_RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST;
}

// Linux XP2 RVA 0x206f320
int GameCore::Game::GlobalParameters::DIPLOMATIC_VICTORY_POINTS_REQUIRED() const { return m_DIPLOMATIC_VICTORY_POINTS_REQUIRED; }

// Linux XP2 RVA 0x2bea3f0
int GameCore::Game::GlobalParameters::ESPIONAGE_ESCAPE_BASE_CHANCE() const { return m_ESPIONAGE_ESCAPE_BASE_CHANCE; }

// Linux XP2 RVA 0x2bea420
int GameCore::Game::GlobalParameters::ESPIONAGE_ESCAPE_COUNTERSPY_LEVEL_MODIFIER() const { return m_ESPIONAGE_ESCAPE_COUNTERSPY_LEVEL_MODIFIER; }

// Linux XP2 RVA 0x2bea400
int GameCore::Game::GlobalParameters::ESPIONAGE_ESCAPE_LEVEL_BOOST() const { return m_ESPIONAGE_ESCAPE_LEVEL_BOOST; }

// Linux XP2 RVA 0x2bea430
int GameCore::Game::GlobalParameters::ESPIONAGE_ESCAPE_POLICE_CORRECT_MODIFIER() const { return m_ESPIONAGE_ESCAPE_POLICE_CORRECT_MODIFIER; }

// Linux XP2 RVA 0x20b3db0
int GameCore::Game::GlobalParameters::ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED() const { return m_ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED; }

// Linux XP2 RVA 0x2dbcc70
int GameCore::Game::GlobalParameters::ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED() const { return m_ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED; }

// Linux XP2 RVA 0x2dbde50
int GameCore::Game::GlobalParameters::ESPIONAGE_FOMENT_UNREST_BASE_IDENTITY_CHANGE() const { return m_ESPIONAGE_FOMENT_UNREST_BASE_IDENTITY_CHANGE; }

// Linux XP2 RVA 0x2dbde30
int GameCore::Game::GlobalParameters::ESPIONAGE_FOMENT_UNREST_BASE_LOYALTY_CHANGE() const { return m_ESPIONAGE_FOMENT_UNREST_BASE_LOYALTY_CHANGE; }

// Linux XP2 RVA 0x2dbde60
int GameCore::Game::GlobalParameters::ESPIONAGE_FOMENT_UNREST_LEVEL_IDENTITY_CHANGE() const { return m_ESPIONAGE_FOMENT_UNREST_LEVEL_IDENTITY_CHANGE; }

// Linux XP2 RVA 0x2dbde40
int GameCore::Game::GlobalParameters::ESPIONAGE_FOMENT_UNREST_LEVEL_LOYALTY_CHANGE() const { return m_ESPIONAGE_FOMENT_UNREST_LEVEL_LOYALTY_CHANGE; }

// Linux XP2 RVA 0x242bd20
int GameCore::Game::GlobalParameters::ESPIONAGE_NEUTRALIZE_GOVERNOR_BASE_TURNS() const { return m_ESPIONAGE_NEUTRALIZE_GOVERNOR_BASE_TURNS; }

// Linux XP2 RVA 0x2d2caf0
bool GameCore::Game::GlobalParameters::GOVERNMENT_ALLOW_EMPTY_POLICY_SLOTS() const { return m_GOVERNMENT_ALLOW_EMPTY_POLICY_SLOTS; }

// Linux XP2 RVA 0x2a81320
bool GameCore::Game::GlobalParameters::GOVERNMENT_UNLOCK_WITH_FAITH() const { return m_GOVERNMENT_UNLOCK_WITH_FAITH; }

// Linux XP2 RVA 0x2d2cae0
bool GameCore::Game::GlobalParameters::POLICY_REQUIRE_CITIES() const { return m_POLICY_REQUIRE_CITIES; }

// Linux XP2 RVA 0x2a2e480
int GameCore::Game::GlobalParameters::TECH_COST_PERCENT_CHANGE_AFTER_GAME_ERA() const { return m_TECH_COST_PERCENT_CHANGE_AFTER_GAME_ERA; }

// Linux XP2 RVA 0x2a2e490
int GameCore::Game::GlobalParameters::TECH_COST_PERCENT_CHANGE_BEFORE_GAME_ERA() const { return m_TECH_COST_PERCENT_CHANGE_BEFORE_GAME_ERA; }

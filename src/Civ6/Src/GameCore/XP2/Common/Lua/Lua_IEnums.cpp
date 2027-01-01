#include "CivTech/Libs/Lua/Lua_Common.h"

#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IEnums.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

namespace GameCore {

extern YieldTypes YIELD_FOOD;

extern YieldTypes YIELD_PRODUCTION;

extern YieldTypes YIELD_GOLD;

extern YieldTypes YIELD_SCIENCE;

extern YieldTypes YIELD_CULTURE;

extern YieldTypes YIELD_FAITH;

} // namespace GameCore

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cac3a0
void IEnums::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x2cac3b0
int IEnums::pRegister(lua_State* L) {
    EnumStart(L, "GameDefines");
    pRegisterEnum(L, "MAX_PLAYERS", 64);
    pRegisterEnum(L, "MAX_MAJOR_CIVS", 22);
    EnumEnd(L);

    EnumStart(L, "DomainTypes");
    pRegisterEnum(L, "NO_DOMAIN", -1);
    pRegisterEnum(L, "DOMAIN_SEA", 0);
    pRegisterEnum(L, "DOMAIN_AIR", 1);
    pRegisterEnum(L, "DOMAIN_LAND", 2);
    pRegisterEnum(L, "DOMAIN_IMMOBILE", 3);
    pRegisterEnum(L, "DOMAIN_HOVER", 4);
    pRegisterEnum(L, "NUM_DOMAIN_TYPES", 5);
    EnumEnd(L);

    EnumStart(L, "ActivityTypes");
    pRegisterEnum(L, "NO_ACTIVITY", -1);
    pRegisterEnum(L, "ACTIVITY_AWAKE", 1797587246);
    pRegisterEnum(L, "ACTIVITY_HOLD", 75236491);
    pRegisterEnum(L, "ACTIVITY_SLEEP", 38434027);
    pRegisterEnum(L, "ACTIVITY_HEAL", -1298237662);
    pRegisterEnum(L, "ACTIVITY_SENTRY", -793848223);
    pRegisterEnum(L, "ACTIVITY_INTERCEPT", 1609677791);
    pRegisterEnum(L, "ACTIVITY_OPERATION", 1225574625);
    EnumEnd(L);

    EnumStart(L, "DirectionTypes");
    pRegisterEnum(L, "NO_DIRECTION", -1);
    pRegisterEnum(L, "DIRECTION_NORTHEAST", 0);
    pRegisterEnum(L, "DIRECTION_EAST", 1);
    pRegisterEnum(L, "DIRECTION_SOUTHEAST", 2);
    pRegisterEnum(L, "DIRECTION_SOUTHWEST", 3);
    pRegisterEnum(L, "DIRECTION_WEST", 4);
    pRegisterEnum(L, "DIRECTION_NORTHWEST", 5);
    pRegisterEnum(L, "NUM_DIRECTION_TYPES", 6);
    EnumEnd(L);

    EnumStart(L, "FlowDirectionTypes");
    pRegisterEnum(L, "NO_FLOWDIRECTION", -1);
    pRegisterEnum(L, "FLOWDIRECTION_NORTH", 0);
    pRegisterEnum(L, "FLOWDIRECTION_NORTHEAST", 1);
    pRegisterEnum(L, "FLOWDIRECTION_SOUTHEAST", 2);
    pRegisterEnum(L, "FLOWDIRECTION_SOUTH", 3);
    pRegisterEnum(L, "FLOWDIRECTION_SOUTHWEST", 4);
    pRegisterEnum(L, "FLOWDIRECTION_NORTHWEST", 5);
    pRegisterEnum(L, "NUM_FLOWDIRECTION_TYPES", 6);
    pRegisterEnum(L, "FLOWDIRECTION_NORTH_MASK", 1);
    pRegisterEnum(L, "FLOWDIRECTION_SOUTH_MASK", 2);
    pRegisterEnum(L, "FLOWDIRECTION_SOUTHEAST_MASK", 4);
    pRegisterEnum(L, "FLOWDIRECTION_NORTHWEST_MASK", 8);
    pRegisterEnum(L, "FLOWDIRECTION_SOUTHWEST_MASK", 16);
    pRegisterEnum(L, "FLOWDIRECTION_NORTHEAST_MASK", 32);
    EnumEnd(L);

    EnumStart(L, "MomentDataTypes");
    pRegisterEnum(L, "NO_MOMENT_DATA", -1);
    pRegisterEnum(L, "MOMENT_DATA_BELIEF", -610957);
    pRegisterEnum(L, "MOMENT_DATA_BUILDING", 1713643131);
    pRegisterEnum(L, "MOMENT_DATA_CITY_STATE_PLAYER", -727859313);
    pRegisterEnum(L, "MOMENT_DATA_CIVIC", 1990399492);
    pRegisterEnum(L, "MOMENT_DATA_CONTINENT", -1018874305);
    pRegisterEnum(L, "MOMENT_DATA_DISTRICT", -1232458968);
    pRegisterEnum(L, "MOMENT_DATA_EMERGENCY", -1990251682);
    pRegisterEnum(L, "MOMENT_DATA_FEATURE", 1398896881);
    pRegisterEnum(L, "MOMENT_DATA_GOVERNMENT", -1386074123);
    pRegisterEnum(L, "MOMENT_DATA_GOVERNOR", 369216204);
    pRegisterEnum(L, "MOMENT_DATA_GREAT_PERSON_INDIVIDUAL", -422107292);
    pRegisterEnum(L, "MOMENT_DATA_GREAT_WORK", 604219298);
    pRegisterEnum(L, "MOMENT_DATA_IMPROVEMENT", 1386954814);
    pRegisterEnum(L, "MOMENT_DATA_NAMED_RIVER", 637571079);
    pRegisterEnum(L, "MOMENT_DATA_NAMED_VOLCANO", 77207505);
    pRegisterEnum(L, "MOMENT_DATA_OLD_RELIGION", -996596052);
    pRegisterEnum(L, "MOMENT_DATA_PLAYER_ERA", 1306798379);
    pRegisterEnum(L, "MOMENT_DATA_PROJECT", 1661328761);
    pRegisterEnum(L, "MOMENT_DATA_RANDOM_EVENT", 891829712);
    pRegisterEnum(L, "MOMENT_DATA_RELIGION", -1759605930);
    pRegisterEnum(L, "MOMENT_DATA_RESOLUTION", -70954273);
    pRegisterEnum(L, "MOMENT_DATA_RESOURCE", 1004178361);
    pRegisterEnum(L, "MOMENT_DATA_TARGET_PLAYER", -1493285436);
    pRegisterEnum(L, "MOMENT_DATA_TARGET_PLAYER_ERA", 1453187739);
    pRegisterEnum(L, "MOMENT_DATA_TECHNOLOGY", -227209448);
    pRegisterEnum(L, "MOMENT_DATA_UNIT", -1590237054);
    pRegisterEnum(L, "MOMENT_DATA_WAR", -385679944);
    pRegisterEnum(L, "MOMENT_DATA_HERO_CLASS", 1942900283);
    EnumEnd(L);

    EnumStart(L, "AdjacencyBonusTypes");
    pRegisterEnum(L, "NO_ADJACENCY", -1);
    pRegisterEnum(L, "ADJACENCY_DISTRICT", 0);
    pRegisterEnum(L, "ADJACENCY_FEATURE", 1);
    pRegisterEnum(L, "ADJACENCY_IMPROVEMENT", 2);
    pRegisterEnum(L, "ADJACENCY_NATURAL_WONDER", 3);
    pRegisterEnum(L, "ADJACENCY_RESOURCE", 4);
    pRegisterEnum(L, "ADJACENCY_RESOURCE_CLASS", 5);
    pRegisterEnum(L, "ADJACENCY_RIVER", 6);
    pRegisterEnum(L, "ADJACENCY_SEA_RESOURCE", 7);
    pRegisterEnum(L, "ADJACENCY_TERRAIN", 8);
    pRegisterEnum(L, "ADJACENCY_WONDER", 9);
    EnumEnd(L);

    EnumStart(L, "GovernmentBonusTypes");
    pRegisterEnum(L, "NO_GOVERNMENTBONUS", -1);
    pRegisterEnum(L, "GOVERNMENTBONUS_WONDER_CONSTRUCTION", 1498660760);
    pRegisterEnum(L, "GOVERNMENTBONUS_COMBAT_EXPERIENCE", -937828189);
    pRegisterEnum(L, "GOVERNMENTBONUS_GREAT_PEOPLE", -126853888);
    pRegisterEnum(L, "GOVERNMENTBONUS_ENVOYS", -378754727);
    pRegisterEnum(L, "GOVERNMENTBONUS_FAITH_PURCHASES", -1034861575);
    pRegisterEnum(L, "GOVERNMENTBONUS_GOLD_PURCHASES", 1966128485);
    pRegisterEnum(L, "GOVERNMENTBONUS_UNIT_PRODUCTION", 1029697954);
    pRegisterEnum(L, "GOVERNMENTBONUS_OVERALL_PRODUCTION", -1046477358);
    pRegisterEnum(L, "GOVERNMENTBONUS_DISTRICT_PROJECTS", -1124165192);
    pRegisterEnum(L, "GOVERNMENTBONUS_DISTRICT_PRODUCTION", 18011027);
    EnumEnd(L);

    EnumStart(L, "EndTurnBlockingTypes");
    pRegisterEnum(L, "NO_ENDTURN_BLOCKING", 0);
    pRegisterEnum(L, "ENDTURN_BLOCKING_ARTIFACT", -234935529);
    pRegisterEnum(L, "ENDTURN_BLOCKING_BELIEF", 163551189);
    pRegisterEnum(L, "ENDTURN_BLOCKING_CITY_RANGE_ATTACK", 103424869);
    pRegisterEnum(L, "ENDTURN_BLOCKING_CIVIC", -2034242607);
    pRegisterEnum(L, "ENDTURN_BLOCKING_CLAIM_GREAT_PERSON", -1001639762);
    pRegisterEnum(L, "ENDTURN_BLOCKING_CONSIDER_GOVERNMENT_CHANGE", 1472003650);
    pRegisterEnum(L, "ENDTURN_BLOCKING_CONSIDER_RAZE_CITY", -183444029);
    pRegisterEnum(L, "ENDTURN_BLOCKING_DISTRICT_RANGE_ATTACK", -76578136);
    pRegisterEnum(L, "ENDTURN_BLOCKING_FILL_CIVIC_SLOT", -1610199318);
    pRegisterEnum(L, "ENDTURN_BLOCKING_GIVE_INFLUENCE_TOKEN", -148733181);
    pRegisterEnum(L, "ENDTURN_BLOCKING_PANTHEON", -1679521882);
    pRegisterEnum(L, "ENDTURN_BLOCKING_PRODUCTION", -513644209);
    pRegisterEnum(L, "ENDTURN_BLOCKING_RELIGION", -1454391358);
    pRegisterEnum(L, "ENDTURN_BLOCKING_RESEARCH", -286188551);
    pRegisterEnum(L, "ENDTURN_BLOCKING_SPY_CHOOSE_DRAGNET_PRIORITY", 2048525187);
    pRegisterEnum(L, "ENDTURN_BLOCKING_SPY_CHOOSE_ESCAPE_ROUTE", 1385632321);
    pRegisterEnum(L, "ENDTURN_BLOCKING_STACKED_UNITS", -410341495);
    pRegisterEnum(L, "ENDTURN_BLOCKING_UNITS", 23669119);
    pRegisterEnum(L, "ENDTURN_BLOCKING_UNIT_NEEDS_ORDERS", 616404169);
    pRegisterEnum(L, "ENDTURN_BLOCKING_UNIT_PROMOTION", 1706768628);
    pRegisterEnum(L, "ENDTURN_BLOCKING_GOVERNOR_APPOINTMENT", 934074454);
    pRegisterEnum(L, "ENDTURN_BLOCKING_GOVERNOR_OPPORTUNITY", 1243472837);
    pRegisterEnum(L, "ENDTURN_BLOCKING_GOVERNOR_PROMOTION", 1984622812);
    pRegisterEnum(L, "ENDTURN_BLOCKING_GOVERNOR_IDLE", 781040163);
    pRegisterEnum(L, "ENDTURN_BLOCKING_CONSIDER_DISLOYAL_CITY", -619606592);
    pRegisterEnum(L, "ENDTURN_BLOCKING_EMERGENCY_NEEDS_ATTENTION", 1880388154);
    pRegisterEnum(L, "ENDTURN_BLOCKING_COMMEMORATION_AVAILABLE", 829959847);
    pRegisterEnum(L, "ENDTURN_BLOCKING_WORLD_CONGRESS_LOOK", 1731122433);
    pRegisterEnum(L, "ENDTURN_BLOCKING_WORLD_CONGRESS_SESSION", -1205529243);
    EnumEnd(L);

    EnumStart(L, "ActionTypes");
    pRegisterEnum(L, "NO_ACTION", -1);
    pRegisterEnum(L, "ACTION_ENDTURN", 751412917);
    pRegisterEnum(L, "ACTION_RETIRE", -246527618);
    pRegisterEnum(L, "ACTION_UNREADYTURN", -1112841155);
    EnumEnd(L);

    EnumStart(L, "RouteTypes");
    pRegisterEnum(L, "NONE", -1);
    EnumEnd(L);

    EnumStart(L, "EraTypes");
    pRegisterEnum(L, "NONE", -1);
    EnumEnd(L);

    EnumStart(L, "PlayerTypes");
    pRegisterEnum(L, "NONE", -1);
    pRegisterEnum(L, "OBSERVER", 1000);
    EnumEnd(L);

    EnumStart(L, "UnitOperationTypes");
    pRegisterEnum(L, "TYPE", 1531887484);
    pRegisterEnum(L, "ALERT", -448283625);
    pRegisterEnum(L, "AIR_ATTACK", 526596894);
    pRegisterEnum(L, "BUILD_CAMPUS", 1829614479);
    pRegisterEnum(L, "BUILD_ENCAMPMENT", 1207795161);
    pRegisterEnum(L, "BUILD_ENTERTAINMENT_COMPLEX", 1873442920);
    pRegisterEnum(L, "BUILD_HARBOR", -684148266);
    pRegisterEnum(L, "BUILD_HOLY_SITE", -1609725916);
    pRegisterEnum(L, "BUILD_IMPROVEMENT", 492889976);
    pRegisterEnum(L, "BUILD_IMPROVEMENT_ADJACENT", 945035974);
    pRegisterEnum(L, "BUILD_ROUTE", 115772143);
    pRegisterEnum(L, "BUILD_THEATER_DISTRICT", 2145102682);
    pRegisterEnum(L, "CLEAR_CONTAMINATION", -1786598626);
    pRegisterEnum(L, "COASTAL_RAID", -809912991);
    pRegisterEnum(L, "DEPLOY", 336935588);
    pRegisterEnum(L, "DISEMBARK", 843993831);
    pRegisterEnum(L, "EXECUTE_SCRIPT", -1517241786);
    pRegisterEnum(L, "EMBARK", 287618003);
    pRegisterEnum(L, "FOUND_CITY", 1463004268);
    pRegisterEnum(L, "FORTIFY", -744032280);
    pRegisterEnum(L, "HARVEST_RESOURCE", -201164084);
    pRegisterEnum(L, "MAKE_TRADE_ROUTE", -2089494188);
    pRegisterEnum(L, "MOVE_TO", 1477390184);
    pRegisterEnum(L, "MOVE_TO_UNIT", 1493464420);
    pRegisterEnum(L, "PILLAGE", 1216730916);
    pRegisterEnum(L, "RANGE_ATTACK", 164636970);
    pRegisterEnum(L, "REBASE", -1054550409);
    pRegisterEnum(L, "REMOVE_FEATURE", -771890458);
    pRegisterEnum(L, "REMOVE_IMPROVEMENT", -1314704092);
    pRegisterEnum(L, "REPAIR", 147469951);
    pRegisterEnum(L, "RETRAIN", 1105137311);
    pRegisterEnum(L, "ROUTE_TO", 1092273887);
    pRegisterEnum(L, "SPY_COUNTERSPY", -2005926703);
    pRegisterEnum(L, "SPY_DISRUPT_ROCKETRY", -1021949976);
    pRegisterEnum(L, "SPY_FABRICATE_SCANDAL", -1766334630);
    pRegisterEnum(L, "SPY_FOMENT_UNREST", -1512775255);
    pRegisterEnum(L, "SPY_GAIN_SOURCES", -311249027);
    pRegisterEnum(L, "SPY_GREAT_WORK_HEIST", 485545794);
    pRegisterEnum(L, "SPY_LISTENING_POST", -955496600);
    pRegisterEnum(L, "SPY_NEUTRALIZE_GOVERNOR", -1064658215);
    pRegisterEnum(L, "SPY_RECRUIT_PARTISANS", -713713573);
    pRegisterEnum(L, "SPY_SABOTAGE_PRODUCTION", 163704001);
    pRegisterEnum(L, "SPY_SIPHON_FUNDS", 574548564);
    pRegisterEnum(L, "SPY_STEAL_TECH_BOOST", -664243095);
    pRegisterEnum(L, "SPY_TRAVEL_NEW_CITY", -1295211657);
    pRegisterEnum(L, "SPY_ZOMBIFY", -1939380969);
    pRegisterEnum(L, "SWAP_UNITS", 2141324753);
    pRegisterEnum(L, "TELEPORT_TO_CITY", 509098169);
    pRegisterEnum(L, "UPGRADE", -765466194);
    pRegisterEnum(L, "WAIT_FOR", -877463231);
    pRegisterEnum(L, "WMD_STRIKE", -1729320470);
    pRegisterEnum(L, "PARAM_OPERATION_TYPE", 1362976567);
    pRegisterEnum(L, "PARAM_FLAGS", -967143770);
    pRegisterEnum(L, "PARAM_MODIFIERS", -1749939689);
    pRegisterEnum(L, "PARAM_X0", 1400339205);
    pRegisterEnum(L, "PARAM_Y0", 1248610884);
    pRegisterEnum(L, "PARAM_X1", 611339155);
    pRegisterEnum(L, "PARAM_Y1", 1030453970);
    pRegisterEnum(L, "PARAM_DIRECTIVE", 2105759047);
    pRegisterEnum(L, "PARAM_UNIT0_PLAYER", -689016953);
    pRegisterEnum(L, "PARAM_UNIT0_ID", 1133126720);
    pRegisterEnum(L, "PARAM_UNIT1_PLAYER", 440692505);
    pRegisterEnum(L, "PARAM_UNIT1_ID", -80329947);
    pRegisterEnum(L, "PARAM_CITY0_PLAYER", 1072684823);
    pRegisterEnum(L, "PARAM_CITY0_ID", 2065823638);
    pRegisterEnum(L, "PARAM_CITY1_PLAYER", -213524599);
    pRegisterEnum(L, "PARAM_CITY1_ID", -1013083917);
    pRegisterEnum(L, "PARAM_RESOURCE0_TYPE", -153243594);
    pRegisterEnum(L, "PARAM_IMPROVEMENT0_TYPE", -875860043);
    pRegisterEnum(L, "PARAM_PROMOTION0_TYPE", 486998853);
    pRegisterEnum(L, "PARAM_WMD0_TYPE", -603361542);
    pRegisterEnum(L, "PARAM_X", 1400339205);
    pRegisterEnum(L, "PARAM_Y", 1248610884);
    pRegisterEnum(L, "PARAM_UNIT_PLAYER", -689016953);
    pRegisterEnum(L, "PARAM_UNIT_ID", 1133126720);
    pRegisterEnum(L, "PARAM_CITY_PLAYER", 1072684823);
    pRegisterEnum(L, "PARAM_CITY_ID", 2065823638);
    pRegisterEnum(L, "PARAM_RESOURCE_TYPE", -153243594);
    pRegisterEnum(L, "PARAM_IMPROVEMENT_TYPE", -875860043);
    pRegisterEnum(L, "PARAM_WMD_TYPE", -603361542);
    pRegisterEnum(L, "PARAM_TARGET_LOCATION", 775855212);
    pRegisterEnum(L, "PARAM_SOURCE_LOCATION", 1913945486);
    pRegisterEnum(L, "PARAM_TURN", -1484526924);
    EnumEnd(L);

    EnumStart(L, "UnitOperationMoveModifiers");
    pRegisterEnum(L, "NONE", 0);
    pRegisterEnum(L, "TERRITORY_NO_UNEXPLORED", 1);
    pRegisterEnum(L, "TERRITORY_NO_ENEMY", 2);
    pRegisterEnum(L, "IGNORE_STACKING", 4);
    pRegisterEnum(L, "IGNORE_DANGER", 8);
    pRegisterEnum(L, "ATTACK", 16);
    pRegisterEnum(L, "DECLARE_WAR", 32);
    pRegisterEnum(L, "MAXIMIZE_EXPLORE", 64);
    pRegisterEnum(L, "STAY_ON_LAND", 128);
    pRegisterEnum(L, "ANY_ROUTE", 512);
    pRegisterEnum(L, "ROUTE_ALLOW_UNEXPLORED", 1024);
    pRegisterEnum(L, "IGNORE_ZOC", 2048);
    pRegisterEnum(L, "IGNORE_STACKING_AFTER_TURN", 4096);
    pRegisterEnum(L, "MOVE_IGNORE_UNEXPLORED_DESTINATION", 16384);
    EnumEnd(L);

    EnumStart(L, "UnitOperationResults");
    pRegisterEnum(L, "PLOTS", 1933683541);
    pRegisterEnum(L, "CITIES", 734809777);
    pRegisterEnum(L, "UNITS", 354783260);
    pRegisterEnum(L, "IMPROVEMENTS", -2060214815);
    pRegisterEnum(L, "BEST_IMPROVEMENT", -1415843204);
    pRegisterEnum(L, "PROMOTIONS", 827475943);
    pRegisterEnum(L, "MODIFIERS", 628984671);
    pRegisterEnum(L, "NONE", 0);
    pRegisterEnum(L, "IS_INDIRECT", -1031609416);
    pRegisterEnum(L, "IS_BLOCKED", -1892862416);
    pRegisterEnum(L, "MODIFIER_IS_TARGET", 889110605);
    pRegisterEnum(L, "MODIFIER_NONE", 0);
    pRegisterEnum(L, "FAILURE_REASONS", -2028665063);
    pRegisterEnum(L, "ACTION_NAME", 527363920);
    pRegisterEnum(L, "ADDITIONAL_DESCRIPTION", -1554772595);
    pRegisterEnum(L, "UNIT_TYPE", 1007545435);
    pRegisterEnum(L, "FEATURE_TYPE", -1804449599);
    pRegisterEnum(L, "ROUTE_TYPE", 991104635);
    EnumEnd(L);

    EnumStart(L, "CityOperationTypes");
    pRegisterEnum(L, "BUILD", 739199558);
    pRegisterEnum(L, "PARAM_FLAGS", -967143770);
    pRegisterEnum(L, "PARAM_MODIFIERS", -1749939689);
    pRegisterEnum(L, "PARAM_BUILDING_TYPE", -1254747886);
    pRegisterEnum(L, "PARAM_DISTRICT_TYPE", 1605245423);
    pRegisterEnum(L, "PARAM_UNIT_TYPE", -1899860717);
    pRegisterEnum(L, "PARAM_PROJECT_TYPE", -1476156085);
    pRegisterEnum(L, "PARAM_PRODUCTION_TYPE", 87749806);
    pRegisterEnum(L, "MILITARY_FORMATION_TYPE", 2126768863);
    pRegisterEnum(L, "PARAM_INSERT_MODE", -1406149623);
    pRegisterEnum(L, "PARAM_QUEUE_LOCATION", 784264915);
    pRegisterEnum(L, "PARAM_QUEUE_SOURCE_LOCATION", -698843635);
    pRegisterEnum(L, "PARAM_QUEUE_DESTINATION_LOCATION", -1606574950);
    pRegisterEnum(L, "VALUE_PREPEND", 970587057);
    pRegisterEnum(L, "VALUE_APPEND", 369690394);
    pRegisterEnum(L, "VALUE_EXCLUSIVE", -1744919098);
    pRegisterEnum(L, "VALUE_INSERT_AT", -744473481);
    pRegisterEnum(L, "VALUE_POP_FRONT", -1485233534);
    pRegisterEnum(L, "VALUE_POP_BACK", 1406784077);
    pRegisterEnum(L, "VALUE_REMOVE_AT", 721464898);
    pRegisterEnum(L, "VALUE_REPLACE_AT", -1382837362);
    pRegisterEnum(L, "VALUE_SWAP", -1176693892);
    pRegisterEnum(L, "VALUE_MOVE_TO", -162440976);
    pRegisterEnum(L, "VALUE_CLEAR", 1866931212);
    pRegisterEnum(L, "PARAM_X0", 1400339205);
    pRegisterEnum(L, "PARAM_Y0", 1248610884);
    pRegisterEnum(L, "PARAM_X1", 611339155);
    pRegisterEnum(L, "PARAM_Y1", 1030453970);
    pRegisterEnum(L, "PARAM_UNIT0_PLAYER", -689016953);
    pRegisterEnum(L, "PARAM_UNIT0_ID", 1133126720);
    pRegisterEnum(L, "PARAM_UNIT1_PLAYER", 440692505);
    pRegisterEnum(L, "PARAM_UNIT1_ID", -80329947);
    pRegisterEnum(L, "PARAM_CITY0_PLAYER", 1072684823);
    pRegisterEnum(L, "PARAM_CITY0_ID", 2065823638);
    pRegisterEnum(L, "PARAM_CITY1_PLAYER", -213524599);
    pRegisterEnum(L, "PARAM_CITY1_ID", -1013083917);
    pRegisterEnum(L, "PARAM_X", 1400339205);
    pRegisterEnum(L, "PARAM_Y", 1248610884);
    pRegisterEnum(L, "PARAM_UNIT_PLAYER", -689016953);
    pRegisterEnum(L, "PARAM_UNIT_ID", 1133126720);
    pRegisterEnum(L, "PARAM_CITY0_PLAYER", 1072684823);
    pRegisterEnum(L, "PARAM_CITY0_ID", 2065823638);
    EnumEnd(L);

    EnumStart(L, "CityOperationResults");
    pRegisterEnum(L, "PLOTS", 1933683541);
    pRegisterEnum(L, "BLOCKED_PLOTS", -1234301467);
    pRegisterEnum(L, "PURCHASABLE_PLOTS", -38888674);
    pRegisterEnum(L, "MOUNTAIN_PLOTS", 745888826);
    pRegisterEnum(L, "CITIES", 734809777);
    pRegisterEnum(L, "UNITS", 354783260);
    pRegisterEnum(L, "MODIFIERS", 628984671);
    pRegisterEnum(L, "NONE", 0);
    pRegisterEnum(L, "FAILURE_REASONS", -2028665063);
    pRegisterEnum(L, "SUCCESS_CONDITIONS", 1706630660);
    pRegisterEnum(L, "CAN_TRAIN_CORPS", 911365466);
    pRegisterEnum(L, "CAN_TRAIN_ARMY", 1533993579);
    pRegisterEnum(L, "CITIZENS", -520936852);
    pRegisterEnum(L, "MAX_CITIZENS", 562450335);
    pRegisterEnum(L, "LOCKED_CITIZENS", 507961694);
    pRegisterEnum(L, "NO_SUITABLE_LOCATION", 1123977288);
    EnumEnd(L);

    EnumStart(L, "CityCommandTypes");
    pRegisterEnum(L, "PURCHASE", 1490793096);
    pRegisterEnum(L, "RANGE_ATTACK", -1967338303);
    pRegisterEnum(L, "SET_FOCUS", -1927260886);
    pRegisterEnum(L, "DESTROY", 2071124458);
    pRegisterEnum(L, "MANAGE", 729125427);
    pRegisterEnum(L, "WMD_STRIKE", 681683161);
    pRegisterEnum(L, "SWAP_TILE_OWNER", -1198206025);
    pRegisterEnum(L, "NAME_CITY", -678358572);
    pRegisterEnum(L, "PARAM_FLAGS", -967143770);
    pRegisterEnum(L, "PARAM_MODIFIERS", -1749939689);
    pRegisterEnum(L, "PARAM_BUILDING_TYPE", -1254747886);
    pRegisterEnum(L, "PARAM_DISTRICT_TYPE", 1605245423);
    pRegisterEnum(L, "PARAM_UNIT_TYPE", -1899860717);
    pRegisterEnum(L, "PARAM_PROJECT_TYPE", -1476156085);
    pRegisterEnum(L, "PARAM_PLOT_PURCHASE", -780910418);
    pRegisterEnum(L, "PARAM_MANAGE_CITIZEN", 1041406338);
    pRegisterEnum(L, "PARAM_SWAP_TILE_OWNER", -468835356);
    pRegisterEnum(L, "PARAM_RANGED_ATTACK", -1480043130);
    pRegisterEnum(L, "PARAM_YIELD_TYPE", 730511874);
    pRegisterEnum(L, "PARAM_WMD_TYPE", -1480090105);
    pRegisterEnum(L, "PARAM_MILITARY_FORMATION_TYPE", 2126768863);
    pRegisterEnum(L, "PARAM_NAME", -645889547);
    pRegisterEnum(L, "PARAM_DATA0", -688065564);
    pRegisterEnum(L, "PARAM_DATA1", -1577335950);
    pRegisterEnum(L, "PARAM_DATA2", 955421384);
    pRegisterEnum(L, "PARAM_DATA3", 1341497950);
    pRegisterEnum(L, "PARAM_X0", 1400339205);
    pRegisterEnum(L, "PARAM_Y0", 1248610884);
    pRegisterEnum(L, "PARAM_X1", 611339155);
    pRegisterEnum(L, "PARAM_Y1", 1030453970);
    pRegisterEnum(L, "PARAM_UNIT0_PLAYER", -689016953);
    pRegisterEnum(L, "PARAM_UNIT0_ID", 1133126720);
    pRegisterEnum(L, "PARAM_UNIT1_PLAYER", 440692505);
    pRegisterEnum(L, "PARAM_UNIT1_ID", -80329947);
    pRegisterEnum(L, "PARAM_CITY0_PLAYER", 1072684823);
    pRegisterEnum(L, "PARAM_CITY0_ID", 2065823638);
    pRegisterEnum(L, "PARAM_CITY1_PLAYER", -213524599);
    pRegisterEnum(L, "PARAM_CITY1_ID", -1013083917);
    pRegisterEnum(L, "PARAM_X", 1400339205);
    pRegisterEnum(L, "PARAM_Y", 1248610884);
    pRegisterEnum(L, "PARAM_UNIT_PLAYER", -689016953);
    pRegisterEnum(L, "PARAM_UNIT_ID", 1133126720);
    pRegisterEnum(L, "PARAM_CITY0_PLAYER", 1072684823);
    pRegisterEnum(L, "PARAM_CITY0_ID", 2065823638);
    EnumEnd(L);

    EnumStart(L, "CityCommandResults");
    pRegisterEnum(L, "PLOTS", 1933683541);
    pRegisterEnum(L, "CITIES", 734809777);
    pRegisterEnum(L, "UNITS", 354783260);
    pRegisterEnum(L, "MODIFIERS", 628984671);
    pRegisterEnum(L, "MODIFIER_IS_TARGET", 889110605);
    pRegisterEnum(L, "MODIFIER_NONE", 0);
    pRegisterEnum(L, "CITIZENS", -520936852);
    pRegisterEnum(L, "MAX_CITIZENS", 562450335);
    pRegisterEnum(L, "LOCKED_CITIZENS", 507961694);
    pRegisterEnum(L, "FAILURE_REASONS", -2028665063);
    EnumEnd(L);

    EnumStart(L, "CityTransferTypes");
    pRegisterEnum(L, "BY_COMBAT", -1173539618);
    pRegisterEnum(L, "BY_GIFT", -1821839791);
    pRegisterEnum(L, "BY_LIBERATION", 361156668);
    pRegisterEnum(L, "BY_CULTURAL_IDENTITY", -738490196);
    EnumEnd(L);

    EnumStart(L, "CityProductionDirectives");
    pRegisterEnum(L, "TRAIN", 0);
    pRegisterEnum(L, "CONSTRUCT", 1);
    pRegisterEnum(L, "ZONE", 2);
    pRegisterEnum(L, "PROJECT", 3);
    EnumEnd(L);

    EnumStart(L, "CityDestroyDirectives");
    pRegisterEnum(L, "LIBERATE_FOUNDER", 0);
    pRegisterEnum(L, "LIBERATE_PREVIOUS_OWNER", 1);
    pRegisterEnum(L, "KEEP", 2);
    pRegisterEnum(L, "RAZE", 3);
    pRegisterEnum(L, "REJECT", 4);
    EnumEnd(L);

    EnumStart(L, "PlayerOperations");
    pRegisterEnum(L, "RESEARCH", 1848062833);
    pRegisterEnum(L, "DIPLOMACY_DECLARE_WAR", -1226544721);
    pRegisterEnum(L, "DIPLOMACY_MAKE_PEACE", 430381936);
    pRegisterEnum(L, "PROGRESS_CIVIC", -1616526040);
    pRegisterEnum(L, "FOUND_PANTHEON", -1770928175);
    pRegisterEnum(L, "FOUND_RELIGION", -1529151563);
    pRegisterEnum(L, "ADD_BELIEF", -125661660);
    pRegisterEnum(L, "GIVE_INFLUENCE_TOKEN", -1712583730);
    pRegisterEnum(L, "RECRUIT_GREAT_PERSON", -387427142);
    pRegisterEnum(L, "REJECT_GREAT_PERSON", 95216200);
    pRegisterEnum(L, "PATRONIZE_GREAT_PERSON", -337724938);
    pRegisterEnum(L, "UNLOCK_POLICIES", -1118702092);
    pRegisterEnum(L, "LEVY_MILITARY", -421340238);
    pRegisterEnum(L, "RETURN_LEVIED_MILITARY", 1638852573);
    pRegisterEnum(L, "SET_ESCAPE_ROUTE", 1668513220);
    pRegisterEnum(L, "CHOOSE_ARTIFACT_PLAYER", 119832067);
    pRegisterEnum(L, "MOVE_GREAT_WORK", 689780862);
    pRegisterEnum(L, "EXECUTE_SCRIPT", -966415096);
    pRegisterEnum(L, "APPOINT_GOVERNOR", -1501144661);
    pRegisterEnum(L, "ASSIGN_GOVERNOR", -109303925);
    pRegisterEnum(L, "PROMOTE_GOVERNOR", 2101193117);
    pRegisterEnum(L, "COMMEMORATE", -1639063591);
    pRegisterEnum(L, "COMPLIMENT_PRIDE_MOMENT", -1614721158);
    pRegisterEnum(L, "REJECT_EMERGENCY", -713122122);
    pRegisterEnum(L, "ACCEPT_EMERGENCY", -306511772);
    pRegisterEnum(L, "WORLD_CONGRESS_RESOLUTION_BID", 1333986929);
    pRegisterEnum(L, "WORLD_CONGRESS_RESOLUTION_VOTE", -1328555624);
    pRegisterEnum(L, "WORLD_CONGRESS_RESOLUTION_SELECTION", -1987551913);
    pRegisterEnum(L, "WORLD_CONGRESS_DISCUSSION_VOTE", 1164749129);
    pRegisterEnum(L, "WORLD_CONGRESS_DISCUSSION_SELECTION", -455647773);
    pRegisterEnum(L, "WORLD_CONGRESS_INDICATE_DESIRE", 539362608);
    pRegisterEnum(L, "WORLD_CONGRESS_LOOKED_AT_AVAILABLE", 460653146);
    pRegisterEnum(L, "WORLD_CONGRESS_SUBMIT_TURN", 891526035);
    pRegisterEnum(L, "START_OBSERVER_MODE", -626756011);
    pRegisterEnum(L, "HIRE_CLAN", -1814742665);
    pRegisterEnum(L, "BRIBE_CLAN", 1378469395);
    pRegisterEnum(L, "RANSOM_CLAN", 1003142980);
    pRegisterEnum(L, "INCITE_CLAN", -760731733);
    pRegisterEnum(L, "NAME_CORPORATION", 337117574);
    pRegisterEnum(L, "PARAM_FLAGS", -967143770);
    pRegisterEnum(L, "PARAM_MODIFIERS", -1749939689);
    pRegisterEnum(L, "PARAM_INSERT_MODE", -1406149623);
    pRegisterEnum(L, "VALUE_PREPEND", 970587057);
    pRegisterEnum(L, "VALUE_APPEND", 369690394);
    pRegisterEnum(L, "VALUE_EXCLUSIVE", -1744919098);
    pRegisterEnum(L, "PARAM_YIELD_TYPE", 730511874);
    pRegisterEnum(L, "PARAM_TECH_TYPE", 347601064);
    pRegisterEnum(L, "PARAM_CIVIC_TYPE", -1508932876);
    pRegisterEnum(L, "PARAM_RESOURCE_TYPE", 473089788);
    pRegisterEnum(L, "PARAM_BELIEF_TYPE", -1538578169);
    pRegisterEnum(L, "PARAM_RELIGION_TYPE", 581065611);
    pRegisterEnum(L, "PARAM_RELIGION_CUSTOM_NAME", 182311263);
    pRegisterEnum(L, "PARAM_CORPORATION_CUSTOM_NAME", 1903365314);
    pRegisterEnum(L, "PARAM_DISTRICT_TYPE", 1605245423);
    pRegisterEnum(L, "PARAM_TEAM_ONE", 1268901326);
    pRegisterEnum(L, "PARAM_TEAM_TWO", 537389401);
    pRegisterEnum(L, "PARAM_PLAYER_ONE", 75700508);
    pRegisterEnum(L, "PARAM_PLAYER_TWO", 1864701323);
    pRegisterEnum(L, "PARAM_OTHER_PLAYER", -1171297121);
    pRegisterEnum(L, "PARAM_GREAT_PERSON_INDIVIDUAL_TYPE", 945800002);
    pRegisterEnum(L, "PARAM_UNIT_ID", -1032884389);
    pRegisterEnum(L, "PARAM_CITY_ONE", 1006900706);
    pRegisterEnum(L, "PARAM_CITY_TWO", 1470241141);
    pRegisterEnum(L, "PARAM_GREAT_WORK_INDEX", -596760912);
    pRegisterEnum(L, "PARAM_BUILDING_TYPE", -1254747886);
    pRegisterEnum(L, "PARAM_SLOT", 732815252);
    pRegisterEnum(L, "PARAM_PLOT_ONE", 227097188);
    pRegisterEnum(L, "PARAM_PLOT_TWO", 1714370291);
    pRegisterEnum(L, "PARAM_CITY_SRC", 640464798);
    pRegisterEnum(L, "PARAM_CITY_DEST", -437071973);
    pRegisterEnum(L, "PARAM_BUILDING_SRC", -2065978008);
    pRegisterEnum(L, "PARAM_BUILDING_DEST", -1316065368);
    pRegisterEnum(L, "PARAM_GOVERNOR_TYPE", -1352788443);
    pRegisterEnum(L, "PARAM_GOVERNOR_PROMOTION_TYPE", 1833686250);
    pRegisterEnum(L, "PARAM_MOMENT_ID", -591453241);
    pRegisterEnum(L, "PARAM_EMERGENCY_TYPE", 355611699);
    pRegisterEnum(L, "PARAM_COMMEMORATION_TYPE", 1783062116);
    pRegisterEnum(L, "PARAM_WORLD_CONGRESS_VOTES", 1255862968);
    pRegisterEnum(L, "PARAM_RESOLUTION_TYPE", 250045277);
    pRegisterEnum(L, "PARAM_DISCUSSION_TYPE", -79424628);
    pRegisterEnum(L, "PARAM_RESOLUTION_SELECTION", -154717099);
    pRegisterEnum(L, "PARAM_RESOLUTION_OPTION", -548217765);
    EnumEnd(L);

    EnumStart(L, "PlayerOperationResults");
    pRegisterEnum(L, "PLOTS", 1933683541);
    pRegisterEnum(L, "CITIES", 734809777);
    pRegisterEnum(L, "UNITS", 354783260);
    pRegisterEnum(L, "IMPROVEMENTS", -2060214815);
    pRegisterEnum(L, "DISTRICTS", -1791529488);
    pRegisterEnum(L, "MODIFIERS", 628984671);
    pRegisterEnum(L, "NONE", 0);
    pRegisterEnum(L, "IS_INDIRECT", -1031609416);
    pRegisterEnum(L, "IS_BLOCKED", -1892862416);
    pRegisterEnum(L, "MODIFIER_IS_TARGET", 889110605);
    pRegisterEnum(L, "MODIFIER_NONE", 0);
    pRegisterEnum(L, "FAILURE_REASONS", -2028665063);
    pRegisterEnum(L, "ACTION_NAME", 527363920);
    pRegisterEnum(L, "ADDITIONAL_DESCRIPTION", -1554772595);
    pRegisterEnum(L, "UNIT_TYPE", 1007545435);
    pRegisterEnum(L, "DISTRICT_TYPE", -1997274709);
    pRegisterEnum(L, "FEATURE_TYPE", -1804449599);
    EnumEnd(L);

    EnumStart(L, "YieldTypes");
    pRegisterEnum(L, "FOOD", static_cast<int>(YIELD_FOOD));
    pRegisterEnum(L, "PRODUCTION", static_cast<int>(YIELD_PRODUCTION));
    pRegisterEnum(L, "GOLD", static_cast<int>(YIELD_GOLD));
    pRegisterEnum(L, "SCIENCE", static_cast<int>(YIELD_SCIENCE));
    pRegisterEnum(L, "CULTURE", static_cast<int>(YIELD_CULTURE));
    pRegisterEnum(L, "FAITH", static_cast<int>(YIELD_FAITH));
    EnumEnd(L);

    EnumStart(L, "UnitCommandTypes");
    pRegisterEnum(L, "TYPE", -1572680103);
    pRegisterEnum(L, "PROMOTE", -1259482049);
    pRegisterEnum(L, "UPGRADE", -750032448);
    pRegisterEnum(L, "AUTOMATE", 893276661);
    pRegisterEnum(L, "WAKE", 200562917);
    pRegisterEnum(L, "CANCEL", 533311341);
    pRegisterEnum(L, "STOP_AUTOMATION", -1667350332);
    pRegisterEnum(L, "DELETE", 1942820504);
    pRegisterEnum(L, "GIFT", -1965031299);
    pRegisterEnum(L, "ENTER_FORMATION", -913294208);
    pRegisterEnum(L, "EXIT_FORMATION", -50443187);
    pRegisterEnum(L, "FORM_CORPS", 487801373);
    pRegisterEnum(L, "FORM_ARMY", -1373423663);
    pRegisterEnum(L, "PLUNDER_TRADE_ROUTE", 1588023784);
    pRegisterEnum(L, "NAME_UNIT", -1389442348);
    pRegisterEnum(L, "DISTRICT_PRODUCTION", -1192882305);
    pRegisterEnum(L, "WONDER_PRODUCTION", 1718431111);
    pRegisterEnum(L, "AIRLIFT", 709929432);
    pRegisterEnum(L, "PARADROP", -665520077);
    pRegisterEnum(L, "PROJECT_PRODUCTION", -1276373037);
    pRegisterEnum(L, "CONDEMN_HERETIC", -597630620);
    pRegisterEnum(L, "PRIORITY_TARGET", -1811256191);
    pRegisterEnum(L, "MOVE_JUMP", -1611127214);
    pRegisterEnum(L, "EXECUTE_SCRIPT", 1299566337);
    pRegisterEnum(L, "KILL_WEAKER_UNIT", 433514076);
    pRegisterEnum(L, "TRANSFORM_UNIT", -1536230479);
    pRegisterEnum(L, "RESTORE_UNIT_MOVES", 1605907890);
    pRegisterEnum(L, "NAVAL_GOLD_RAID", -1684503434);
    pRegisterEnum(L, "RESOURCE_INSPIRE", 1587775839);
    pRegisterEnum(L, "RAID_CLAN", -1387473634);
    pRegisterEnum(L, "DISPERSE_CLAN", 636192518);
    pRegisterEnum(L, "PARAM_UNIT_PLAYER", -689016953);
    pRegisterEnum(L, "PARAM_UNIT_ID", 1133126720);
    pRegisterEnum(L, "PARAM_X", 1400339205);
    pRegisterEnum(L, "PARAM_Y", 1248610884);
    pRegisterEnum(L, "PARAM_CITY_PLAYER", 1072684823);
    pRegisterEnum(L, "PARAM_CITY_ID", 2065823638);
    pRegisterEnum(L, "PARAM_NAME", -645889547);
    pRegisterEnum(L, "PARAM_PROMOTION_TYPE", -927495623);
    EnumEnd(L);

    EnumStart(L, "UnitCommandResults");
    pRegisterEnum(L, "UNITS", 354783260);
    pRegisterEnum(L, "PROMOTIONS", 827475943);
    pRegisterEnum(L, "PLOTS", 1933683541);
    pRegisterEnum(L, "UNIT_TYPE", 1007545435);
    pRegisterEnum(L, "FAILURE_REASONS", -2028665063);
    EnumEnd(L);

    EnumStart(L, "CombatResultParameters");
    pRegisterEnum(L, "ATTACKER", 1431908133);
    pRegisterEnum(L, "DEFENDER", -1632097141);
    pRegisterEnum(L, "INTERCEPTOR", 787125023);
    pRegisterEnum(L, "ANTI_AIR", 493520281);
    pRegisterEnum(L, "ID", 1472654640);
    pRegisterEnum(L, "DAMAGE_TO", 1930175143);
    pRegisterEnum(L, "DAMAGE_FROM", -1522214634);
    pRegisterEnum(L, "FINAL_DAMAGE_TO", -958805242);
    pRegisterEnum(L, "DEFENSE_DAMAGE_TO", 1838009406);
    pRegisterEnum(L, "FINAL_DEFENSE_DAMAGE_TO", 126272016);
    pRegisterEnum(L, "COMBAT_STRENGTH", -1306278355);
    pRegisterEnum(L, "STRENGTH_MODIFIER", 1116922831);
    pRegisterEnum(L, "MAX_HIT_POINTS", -746205821);
    pRegisterEnum(L, "MAX_DEFENSE_HIT_POINTS", -1263136305);
    pRegisterEnum(L, "EXPERIENCE_CHANGE", -1351684353);
    pRegisterEnum(L, "LOCATION", -1779249298);
    pRegisterEnum(L, "ALT_SOURCE_LOCATION", -77002069);
    pRegisterEnum(L, "COMBAT_TYPE", -2102924904);
    pRegisterEnum(L, "COMBAT_SUB_TYPE", 236175385);
    pRegisterEnum(L, "WMD_TYPE", -1480090105);
    pRegisterEnum(L, "WMD_STRIKE_RANGE", 469286896);
    pRegisterEnum(L, "WMD_STATUS", 705738904);
    pRegisterEnum(L, "ERA", 853003252);
    pRegisterEnum(L, "ATTACKER_ADVANCES", 865706498);
    pRegisterEnum(L, "DEFENDER_RETALIATES", 598597112);
    pRegisterEnum(L, "DEFENDER_CAPTURED", 954462304);
    pRegisterEnum(L, "LOCATION_PILLAGED", -278393875);
    pRegisterEnum(L, "VISUALIZE", 432821635);
    pRegisterEnum(L, "ATTACKER_ADVANCED_DURING_VISUALIZATION", -5828522);
    pRegisterEnum(L, "DAMAGE_MEMBER_COUNT", 433239030);
    pRegisterEnum(L, "DAMAGE_MEMBERS", 187265508);
    pRegisterEnum(L, "PREVIEW_TEXT_TERRAIN", 604717500);
    pRegisterEnum(L, "PREVIEW_TEXT_OPPONENT", 1040442389);
    pRegisterEnum(L, "PREVIEW_TEXT_MODIFIER", 1015944983);
    pRegisterEnum(L, "PREVIEW_TEXT_ASSIST", -1335567287);
    pRegisterEnum(L, "PREVIEW_TEXT_HEALTH", -548374316);
    pRegisterEnum(L, "PREVIEW_TEXT_PROMOTION", 1748600892);
    pRegisterEnum(L, "PREVIEW_TEXT_DEFENSES", -1400168025);
    pRegisterEnum(L, "PREVIEW_TEXT_INTERCEPTOR", -1280547148);
    pRegisterEnum(L, "PREVIEW_TEXT_ANTI_AIR", 1094127062);
    pRegisterEnum(L, "PREVIEW_TEXT_RESOURCES", 1178738243);
    EnumEnd(L);

    // XP2 leaves this table and IdentityConversionOutcome on the protected frame.
    EnumStart(L, "MilitaryFormationTypes");
    pRegisterEnum(L, "STANDARD_FORMATION", 0);
    pRegisterEnum(L, "CORPS_FORMATION", 1);
    pRegisterEnum(L, "ARMY_FORMATION", 2);

    EnumStart(L, "IdentityConversionOutcome");
    pRegisterEnum(L, "STABLE", 0);
    pRegisterEnum(L, "LOSING_LOYALTY", 1);
    pRegisterEnum(L, "GAINING_LOYALTY", 2);

    EnumStart(L, "OperationResultsTypes");
    pRegisterEnum(L, "NONE", 0);
    pRegisterEnum(L, "NO_TARGETS", 2);
    pRegisterEnum(L, "NO_SOURCES", 4);
    pRegisterEnum(L, "ALL", 1);
    EnumEnd(L);

    EnumStart(L, "VisibilityLayerTypes");
    pRegisterEnum(L, "TERRAIN", 288690214);
    pRegisterEnum(L, "IMPROVEMENTS", -140290353);
    pRegisterEnum(L, "RESOURCES", -780130161);
    pRegisterEnum(L, "ROUTES", -1465452196);
    pRegisterEnum(L, "STEALTH", -1225486805);
    pRegisterEnum(L, "STEALTH0", -1225486805);
    EnumEnd(L);

    EnumStart(L, "MapLayers");
    pRegisterEnum(L, "ANY", -1);
    pRegisterEnum(L, "PRIMARY", 0);
    pRegisterEnum(L, "TRADE", 1);
    pRegisterEnum(L, "SPY", 2);
    pRegisterEnum(L, "RELIGIOUS", 3);
    EnumEnd(L);

    EnumStart(L, "DefenseTypes");
    pRegisterEnum(L, "DISTRICT_OUTER", 1839557181);
    pRegisterEnum(L, "DISTRICT_GARRISON", 1587009065);
    EnumEnd(L);

    EnumStart(L, "ComponentType");
    pRegisterEnum(L, "UNIT", 1);
    pRegisterEnum(L, "CITY", 2);
    pRegisterEnum(L, "DISTRICT", 3);
    EnumEnd(L);

    EnumStart(L, "EventSubTypes");
    pRegisterEnum(L, "VISIBILITY", -1511087680);
    pRegisterEnum(L, "PILLAGED", 1362298481);
    pRegisterEnum(L, "COMPLETION", -860432962);
    pRegisterEnum(L, "COMBAT", -2108236831);
    pRegisterEnum(L, "DAMAGE", 516910101);
    pRegisterEnum(L, "UNIT", 366026264);
    pRegisterEnum(L, "BUILDING", -660405657);
    pRegisterEnum(L, "DISTRICT", 135083828);
    pRegisterEnum(L, "PROJECT", -284569333);
    pRegisterEnum(L, "PLOT", 2010226114);
    pRegisterEnum(L, "ADD", -1807561070);
    pRegisterEnum(L, "REMOVE", 1736910153);
    pRegisterEnum(L, "CREATE_GREAT_WORK", 306853151);
    pRegisterEnum(L, "CREATE_DISTRICT", -1318797236);
    pRegisterEnum(L, "CREATE_WONDER", -1565627832);
    pRegisterEnum(L, "CREATE_IMPROVEMENT", -414333283);
    pRegisterEnum(L, "CREATE_ROUTE", 1531636673);
    pRegisterEnum(L, "CLEAR_CONTAMINATION", 1112582991);
    pRegisterEnum(L, "CONVERT_BARBARIAN", 1892712414);
    pRegisterEnum(L, "EVANGELIZE_BELIEF", 385235009);
    pRegisterEnum(L, "EXTRACT_ARTIFACT", 1133412002);
    pRegisterEnum(L, "FOUND_CITY", -1828126782);
    pRegisterEnum(L, "FOUND_RELIGION", -1529151563);
    pRegisterEnum(L, "REMOVE_HERESY", 288665268);
    pRegisterEnum(L, "SPREAD_RELIGION", -806509670);
    pRegisterEnum(L, "HARVEST_RESOURCE", 422313589);
    pRegisterEnum(L, "LAUNCH_INQUISITION", 1662217542);
    pRegisterEnum(L, "CREATE_TRADE_ROUTE", 1760038764);
    pRegisterEnum(L, "PILLAGE", -318354571);
    pRegisterEnum(L, "PLANT_FOREST", -289600180);
    pRegisterEnum(L, "REMOVE_FEATURE", -1308035672);
    pRegisterEnum(L, "REPAIR", -2115826600);
    pRegisterEnum(L, "GIVE_RELIGIOUS_HEAL", -61448258);
    pRegisterEnum(L, "ACCEPT_RELIGIOUS_HEAL", -1931863034);
    pRegisterEnum(L, "TOURISM_BOMB", 1204466125);
    EnumEnd(L);

    EnumStart(L, "DefinitionTypes");
    pRegisterEnum(L, "PLAYER", -1759624676);
    pRegisterEnum(L, "PLAYER_TRAIT", 1930941766);
    pRegisterEnum(L, "CULTURE", 1980996878);
    pRegisterEnum(L, "CIVILIZATION", 309302318);
    pRegisterEnum(L, "AGENDA", 602599438);
    pRegisterEnum(L, "TEAM", 227193940);
    pRegisterEnum(L, "HANDICAP", 204544264);
    pRegisterEnum(L, "PLAYER_COLOR", -1270513546);
    pRegisterEnum(L, "TECH", 1339433561);
    pRegisterEnum(L, "IMPROVEMENT", -767798966);
    pRegisterEnum(L, "CLIMATE", -95488750);
    pRegisterEnum(L, "SEA_LEVEL", -2022938822);
    pRegisterEnum(L, "MAP_SIZE", -1662660792);
    pRegisterEnum(L, "GAME_SPEED", -824614769);
    pRegisterEnum(L, "RESOURCE", -2057463899);
    pRegisterEnum(L, "FLAVOR", -1289614291);
    pRegisterEnum(L, "UNIT", 366026264);
    pRegisterEnum(L, "BUILDING", -660405657);
    pRegisterEnum(L, "YIELD", -1309771708);
    pRegisterEnum(L, "FEATURE", -546474877);
    pRegisterEnum(L, "ROUTE", 175054134);
    pRegisterEnum(L, "TERRAIN", 147608148);
    pRegisterEnum(L, "UNIT_PROMOTION", -2065483967);
    pRegisterEnum(L, "DISTRICT", 135083828);
    pRegisterEnum(L, "POLICY", -8766097);
    pRegisterEnum(L, "GOVERNMENT", 1595183200);
    EnumEnd(L);

    EnumStart(L, "NotificationTypes");
    pRegisterEnum(L, "DEFAULT", -880376630);
    pRegisterEnum(L, "CHOOSE_ARTIFACT_PLAYER", 1746522008);
    pRegisterEnum(L, "CHOOSE_TECH", 1496184008);
    pRegisterEnum(L, "CHOOSE_CITY_PRODUCTION", 1090224621);
    pRegisterEnum(L, "CHOOSE_CIVIC", -506211412);
    pRegisterEnum(L, "HOUSING_PREVENTING_GROWTH", -1627667945);
    pRegisterEnum(L, "BARBARIANS_SIGHTED", 709034059);
    pRegisterEnum(L, "NEW_BARBARIAN_CAMP", -388235146);
    pRegisterEnum(L, "CAPITAL_LOST", -164725077);
    pRegisterEnum(L, "TRADE_ROUTE_PLUNDERED", 1789835551);
    pRegisterEnum(L, "CITY_LOW_AMENITIES", -5436138);
    pRegisterEnum(L, "CITY_STARVING", -1169493765);
    pRegisterEnum(L, "CITY_FOOD_FOCUS", -1691878119);
    pRegisterEnum(L, "CITY_LOSING_CULTURAL_IDENTITY", -1923338556);
    pRegisterEnum(L, "FILL_CIVIC_SLOT", 1664197302);
    pRegisterEnum(L, "GIVE_INFLUENCE_TOKEN", 1469786321);
    pRegisterEnum(L, "CHOOSE_BELIEF", 661452396);
    pRegisterEnum(L, "CHOOSE_PANTHEON", -1806242486);
    pRegisterEnum(L, "CHOOSE_RELIGION", -1493314258);
    pRegisterEnum(L, "CLAIM_GREAT_PERSON", -342032810);
    pRegisterEnum(L, "COMMAND_UNITS", -28491459);
    pRegisterEnum(L, "CITY_RANGE_ATTACK", -1181197223);
    pRegisterEnum(L, "CONSIDER_GOVERNMENT_CHANGE", -1228951151);
    pRegisterEnum(L, "CONSIDER_RAZE_CITY", -624946373);
    pRegisterEnum(L, "SPY_CHOOSE_DRAGNET_PRIORITY", 1696695202);
    pRegisterEnum(L, "SPY_CHOOSE_ESCAPE_ROUTE", 601136565);
    pRegisterEnum(L, "SPY_KILLED", -1744967622);
    pRegisterEnum(L, "PLAYER_MET", -1991002055);
    pRegisterEnum(L, "UNIT_PROMOTION_AVAILABLE", 732356881);
    pRegisterEnum(L, "PLAYBYCLOUD_YOURTURN", -739677283);
    pRegisterEnum(L, "PLAYBYCLOUD_UNSEENCOMPLETE", -259414535);
    pRegisterEnum(L, "DIPLOMACY_SESSION", -429794713);
    pRegisterEnum(L, "TREASURY_BANKRUPT", 1843922668);
    pRegisterEnum(L, "CITYSTATE_QUEST_COMPLETED", -1560578217);
    pRegisterEnum(L, "TRADE_ROUTE_CAPACITY_INCREASED", -857438254);
    pRegisterEnum(L, "RELIC_CREATED", -1373139718);
    pRegisterEnum(L, "REBELLION", -196144120);
    pRegisterEnum(L, "PLAYER_DEFEATED", -2052266218);
    pRegisterEnum(L, "PLAYER_INTRODUCED", 985223162);
    pRegisterEnum(L, "SPY_HEIST_GREAT_WORK", 465376541);
    pRegisterEnum(L, "SPY_RECRUIT_PARTISANS", -82618038);
    pRegisterEnum(L, "SPY_SABOTAGED_PRODUCTION", -2051301392);
    pRegisterEnum(L, "SPY_SIPHONED_FUNDS", -1682513203);
    pRegisterEnum(L, "SPY_STOLE_TECH_BOOST", 35021920);
    pRegisterEnum(L, "SPY_DISRUPTED_ROCKETRY", -248259720);
    pRegisterEnum(L, "SPY_MISSION_FAILED", -75846220);
    pRegisterEnum(L, "SPY_CAPTURED", -67379669);
    pRegisterEnum(L, "SPY_MISSION_ABORTED", -989009509);
    pRegisterEnum(L, "SPY_COUNTERSPY_PROMOTED", -578268954);
    pRegisterEnum(L, "SPY_CITY_SOURCES_GAINED", -1338948719);
    pRegisterEnum(L, "SPY_ESCAPED_CAPTURE", 402986100);
    pRegisterEnum(L, "SPY_LISTENING_POST", -1282291114);
    pRegisterEnum(L, "SPY_FLED_CITY", -1197487668);
    pRegisterEnum(L, "SPY_FABRICATE_SCANDAL", -1194254773);
    pRegisterEnum(L, "SPY_FOMENT_UNREST", -1987361494);
    pRegisterEnum(L, "SPY_NEUTRALIZE_GOVERNOR", 2133878153);
    pRegisterEnum(L, "SPY_BREACH_DAM", 1298004698);
    pRegisterEnum(L, "SPY_ENEMY_HEIST_GREAT_WORK", -1922291686);
    pRegisterEnum(L, "SPY_ENEMY_RECRUIT_PARTISANS", 1709252052);
    pRegisterEnum(L, "SPY_ENEMY_SABOTAGED_PRODUCTION", -1248848987);
    pRegisterEnum(L, "SPY_ENEMY_SIPHONED_FUNDS", 51671653);
    pRegisterEnum(L, "SPY_ENEMY_STOLE_TECH_BOOST", -1798874777);
    pRegisterEnum(L, "SPY_ENEMY_DISRUPTED_ROCKETRY", -434464897);
    pRegisterEnum(L, "SPY_ENEMY_CAPTURED", -58213127);
    pRegisterEnum(L, "SPY_ENEMY_KILLED", 809349345);
    pRegisterEnum(L, "SPY_ENEMY_FABRICATE_SCANDAL", 639851221);
    pRegisterEnum(L, "SPY_ENEMY_FOMENT_UNREST", -113553048);
    pRegisterEnum(L, "SPY_ENEMY_NEUTRALIZE_GOVERNOR", -515647130);
    pRegisterEnum(L, "SPY_ENEMY_BREACH_DAM", 1575967311);
    pRegisterEnum(L, "SPY_ZOMBIES", -289945899);
    pRegisterEnum(L, "SPY_ENEMY_ZOMBIES", -15659567);
    pRegisterEnum(L, "DISCOVER_CONTINENT", 875232742);
    pRegisterEnum(L, "WONDER_COMPLETED", 2091697919);
    pRegisterEnum(L, "WONDER_FAILED", 109724530);
    pRegisterEnum(L, "ROADS_UPGRADED", 1549830951);
    pRegisterEnum(L, "MY_DOMINANT_CULTURE", -132909568);
    pRegisterEnum(L, "OTHER_DOMINANT_CULTURE", 347457293);
    pRegisterEnum(L, "MY_CULTURE_VICTORY_SOON", -439873334);
    pRegisterEnum(L, "OTHER_CULTURE_VICTORY_SOON", 1676341900);
    pRegisterEnum(L, "CAN_PURCHASE_WITH_FAITH", 201553861);
    pRegisterEnum(L, "CITY_BESIEGED_BY_OTHER_PLAYER", 399125807);
    pRegisterEnum(L, "TECH_BOOST", 574602822);
    pRegisterEnum(L, "CIVIC_BOOST", -112421107);
    pRegisterEnum(L, "TECH_DISCOVERED", 1901749633);
    pRegisterEnum(L, "CIVIC_DISCOVERED", -1221056848);
    pRegisterEnum(L, "USER_DEFINED_1", -1636606976);
    pRegisterEnum(L, "USER_DEFINED_2", 125439418);
    pRegisterEnum(L, "USER_DEFINED_3", 1887255852);
    pRegisterEnum(L, "USER_DEFINED_4", -300308337);
    pRegisterEnum(L, "USER_DEFINED_5", -1726048231);
    pRegisterEnum(L, "USER_DEFINED_6", 1558947);
    pRegisterEnum(L, "USER_DEFINED_7", 1997601077);
    pRegisterEnum(L, "USER_DEFINED_8", -407903068);
    pRegisterEnum(L, "USER_DEFINED_9", -1867983822);
    pRegisterEnum(L, "PRIDE_MOMENT_RECORDED", 203011657);
    pRegisterEnum(L, "GOVERNOR_ESTABLISHED_IN_CITY", 881497236);
    pRegisterEnum(L, "GOVERNOR_APPOINTMENT_AVAILABLE", 2007978647);
    pRegisterEnum(L, "GOVERNOR_OPPORTUNITY_AVAILABLE", 1723095200);
    pRegisterEnum(L, "GOVERNOR_PROMOTION_AVAILABLE", -418132042);
    pRegisterEnum(L, "GOVERNOR_REMOVED_FROM_CITY", -283710875);
    pRegisterEnum(L, "GOVERNOR_FORCED_REMOVAL_FROM_CITY", -2028772209);
    pRegisterEnum(L, "GOVERNOR_CHANGED_CITIES", -1567452494);
    pRegisterEnum(L, "GOVERNOR_RETURNING_TO_SERVICE", -46811749);
    pRegisterEnum(L, "CONSIDER_DISLOYAL_CITY", 689696900);
    pRegisterEnum(L, "EMERGENCY_DECLARED", -1243853597);
    pRegisterEnum(L, "EMERGENCY_FAILED", 1921275508);
    pRegisterEnum(L, "EMERGENCY_SUCCEEDED", 769447121);
    pRegisterEnum(L, "EMERGENCY_NEEDS_ATTENTION", 2109978993);
    pRegisterEnum(L, "EMERGENCY_AVERTED", -1944678916);
    pRegisterEnum(L, "COMMEMORATION_AVAILABLE", 1077649747);
    pRegisterEnum(L, "COMMEMORATION_WITHOUT_CHOICE", 602701567);
    pRegisterEnum(L, "QUEST_RECORDED", -1239364502);
    pRegisterEnum(L, "FOREIGN_CITY_BECAME_FREE_CITY", 17320653);
    pRegisterEnum(L, "VOLCANO_ACTIVE", -2086317463);
    pRegisterEnum(L, "VOLCANO_INACTIVE", -746066867);
    pRegisterEnum(L, "VOLCANO_ERUPTS_SEV0", -1417433939);
    pRegisterEnum(L, "VOLCANO_ERUPTS_SEV1", -595289029);
    pRegisterEnum(L, "VOLCANO_ERUPTS_SEV2", 1166921089);
    pRegisterEnum(L, "RIVER_FLOODS_SEV0", 626035769);
    pRegisterEnum(L, "RIVER_FLOODS_SEV1", 1381481647);
    pRegisterEnum(L, "RIVER_FLOODS_SEV2", -882971371);
    pRegisterEnum(L, "RIVER_FLOOD_MITIGATED", 767289168);
    pRegisterEnum(L, "STORM_ARRIVED", -384985766);
    pRegisterEnum(L, "STORM_MOVED", 1693405449);
    pRegisterEnum(L, "STORM_DISSIPATED", 775986608);
    pRegisterEnum(L, "CITY_UNPOWERED", -346515419);
    pRegisterEnum(L, "RIVER_FLOOD_MITIGATED", 767289168);
    pRegisterEnum(L, "NOTIFICATION_DROUGHT_ARRIVED", -1427374806);
    pRegisterEnum(L, "NOTIFICATION_DROUGHT_CLEARED", 349520969);
    pRegisterEnum(L, "NOTIFICATION_RISING_SEA_LEVEL_FLOODED", 1615664022);
    pRegisterEnum(L, "NOTIFICATION_RISING_SEA_LEVEL_SUBMERGED", 72230908);
    pRegisterEnum(L, "NOTIFICATION_PLAYER_WMD_DISARMAMENT", -874785157);
    pRegisterEnum(L, "NOTIFICATION_PLAYER_WMD_POSITIVE_ADJUSTMENT", 772186193);
    pRegisterEnum(L, "NOTIFICATION_PLAYER_WMD_NEGATIVE_ADJUSTMENT", -1393137217);
    pRegisterEnum(L, "NOTIFICATION_WORLD_CONGRESS_BLOCKING", 996310584);
    pRegisterEnum(L, "NOTIFICATION_WORLD_CONGRESS_SPECIAL_SESSION_BLOCKING", 895487076);
    pRegisterEnum(L, "NOTIFICATION_WORLD_CONGRESS_SPECIAL_SESSION_NON_BLOCKING", 1903778125);
    pRegisterEnum(L, "NOTIFICATION_WORLD_CONGRESS_SPECIAL_SESSION_CAN_BE_CALLED", -469914873);
    pRegisterEnum(L, "NOTIFICATION_WORLD_CONGRESS_EMERGENCY_CAN_BE_CALLED", 909871109);
    pRegisterEnum(L, "NOTIFICATION_WORLD_CONGRESS_RESULTS", 97016289);
    pRegisterEnum(L, "NOTIFICATION_NUCLEAR_ACCIDENT_SEV0", 1756013585);
    pRegisterEnum(L, "NOTIFICATION_NUCLEAR_ACCIDENT_SEV1", 531469447);
    pRegisterEnum(L, "NOTIFICATION_NUCLEAR_ACCIDENT_SEV2", -2036021955);
    pRegisterEnum(L, "NOTIFICATION_GRIEVANCES_AGAINST_YOU", -2084352726);
    pRegisterEnum(L, "SECRETSOCIETY_DISCOVERED", -908923528);
    pRegisterEnum(L, "SECRETSOCIETY_JOINED", 1591419214);
    pRegisterEnum(L, "SECRETSOCIETY_LEADER_JOINED", -1852938614);
    pRegisterEnum(L, "SECRETSOCIETY_LEVEL_UP", 67108966);
    pRegisterEnum(L, "HERO_DISCOVERED", 1841612282);
    pRegisterEnum(L, "HERO_CREATED", 2059784408);
    pRegisterEnum(L, "HERO_RECALLED", -1097523223);
    pRegisterEnum(L, "HERO_KILLED", 99064686);
    pRegisterEnum(L, "HERO_KILLED_OTHER", -859997714);
    pRegisterEnum(L, "HERO_EXPIRED", -776500693);
    pRegisterEnum(L, "HERO_EXPIRED_OTHER", -1893347763);
    pRegisterEnum(L, "HERO_LOW_LIFESPAN", -169001814);
    pRegisterEnum(L, "HERO_CAN_PURCHASE_WITH_FAITH", -687521414);
    pRegisterEnum(L, "HERO_CLAIM_FAILED", 2029306321);
    pRegisterEnum(L, "NOTIFICATION_INDUSTRY_OPPORTUNITY", -1558401646);
    pRegisterEnum(L, "NOTIFICATION_CORPORATION_OPPORTUNITY", -1625201930);
    pRegisterEnum(L, "NOTIFICATION_PRODUCT_OPPORTUNITY", -14927176);
    pRegisterEnum(L, "NOTIFICATION_CORPORATION_PRODUCT_CREATED", 1068001620);
    pRegisterEnum(L, "NOTIFICATION_CORPORATION_LOST", 1317704662);
    pRegisterEnum(L, "CLAN_CONVERTED_TO_CITY_STATE", -1381450689);
    pRegisterEnum(L, "CLAN_HIRED", 269578790);
    pRegisterEnum(L, "CLAN_RANSOM_PAID", -401137730);
    pRegisterEnum(L, "CLAN_BRIBED", -1907661911);
    pRegisterEnum(L, "CLAN_BRIBE_EXPIRED", -465460661);
    pRegisterEnum(L, "CLAN_INCITED", 828908570);
    pRegisterEnum(L, "CLAN_DISPERSED", 1094407321);
    EnumEnd(L);

    EnumStart(L, "NotificationGroups");
    pRegisterEnum(L, "NONE", -1225125244);
    EnumEnd(L);

    EnumStart(L, "ParameterTypes");
    pRegisterEnum(L, "LOCATION", -1941533124);
    pRegisterEnum(L, "MESSAGE", -992646959);
    pRegisterEnum(L, "SUMMARY", -793992760);
    EnumEnd(L);

    EnumStart(L, "NotificationParameterTypes");
    pRegisterEnum(L, "CanUserDismiss", -1894402815);
    EnumEnd(L);

    EnumStart(L, "PlayerComponentTypes");
    pRegisterEnum(L, "UNDEFINED", 0);
    pRegisterEnum(L, "UNIT", 1);
    pRegisterEnum(L, "CITY", 2);
    pRegisterEnum(L, "DISTRICT", 3);
    pRegisterEnum(L, "FORMATION", 44);
    EnumEnd(L);

    EnumStart(L, "DealValidationResult");
    pRegisterEnum(L, "INVALID", 0);
    pRegisterEnum(L, "VALID", 1);
    pRegisterEnum(L, "MISSING_DEPENDENCY", 2);
    EnumEnd(L);

    EnumStart(L, "DealProposalAction");
    pRegisterEnum(L, "ACCEPTED", 1);
    pRegisterEnum(L, "REJECTED", 2);
    pRegisterEnum(L, "ADJUSTED", 3);
    pRegisterEnum(L, "PROPOSED", 4);
    pRegisterEnum(L, "DEMANDED", 5);
    pRegisterEnum(L, "EQUALIZE", 6);
    pRegisterEnum(L, "INSPECT", 7);
    pRegisterEnum(L, "CLOSED", 8);
    pRegisterEnum(L, "PENDING", 9);
    pRegisterEnum(L, "EQUALIZE_FAILED", 10);
    pRegisterEnum(L, "REJECTED_PERMANENT", 12);
    EnumEnd(L);

    EnumStart(L, "DealDirection");
    pRegisterEnum(L, "INCOMING", 1);
    pRegisterEnum(L, "OUTGOING", 0);
    EnumEnd(L);

    EnumStart(L, "DealItemTypes");
    pRegisterEnum(L, "NONE", 0);
    pRegisterEnum(L, "ALL", -990196750);
    pRegisterEnum(L, "GOLD", 99290615);
    pRegisterEnum(L, "RESOURCES", -1069574269);
    pRegisterEnum(L, "CITIES", -746262857);
    pRegisterEnum(L, "UNITS", 1059848129);
    pRegisterEnum(L, "AGREEMENTS", -1950382900);
    pRegisterEnum(L, "TECHNOLOGY", 1493145601);
    pRegisterEnum(L, "CAPTIVE", -1666338544);
    pRegisterEnum(L, "GREATWORK", 2069453869);
    pRegisterEnum(L, "FAVOR", -1992090236);
    EnumEnd(L);

    EnumStart(L, "DealItemSubTypes");
    pRegisterEnum(L, "NONE", 0);
    EnumEnd(L);

    EnumStart(L, "DealAgreementTypes");
    pRegisterEnum(L, "OPEN_BORDERS", -242352742);
    pRegisterEnum(L, "ALLIANCE", 1764885355);
    pRegisterEnum(L, "MAKE_PEACE", 547027585);
    pRegisterEnum(L, "JOINT_WAR", 594401930);
    pRegisterEnum(L, "THIRD_PARTY_WAR", -1258934878);
    pRegisterEnum(L, "RESEARCH_AGREEMENT", 1618981909);
    EnumEnd(L);

    EnumStart(L, "DiplomacyInitiatorTypes");
    pRegisterEnum(L, "HUMAN", -1379276614);
    pRegisterEnum(L, "AI", 1480878704);
    pRegisterEnum(L, "NONE", -1);
    EnumEnd(L);

    EnumStart(L, "DiplomacyMoodTypes");
    pRegisterEnum(L, "UNDEFINED", -1);
    pRegisterEnum(L, "ANY", 229329601);
    pRegisterEnum(L, "HAPPY", -1236877690);
    pRegisterEnum(L, "NEUTRAL", 1688134677);
    pRegisterEnum(L, "UNHAPPY", -1447609367);
    pRegisterEnum(L, "ENRAGED", -1444735172);
    pRegisterEnum(L, "DEFEATED", -594997270);
    EnumEnd(L);

    EnumStart(L, "DiplomacyActionTypes");
    pRegisterEnum(L, "MAKE_DEAL", -2065048438);
    pRegisterEnum(L, "DENOUNCE", -1778523048);
    pRegisterEnum(L, "SET_WAR_STATE", 1140857447);
    pRegisterEnum(L, "SET_DELEGATION", -1064487821);
    pRegisterEnum(L, "SET_EMBASSY", -407189263);
    pRegisterEnum(L, "SET_OPEN_BORDERS", -1258728403);
    pRegisterEnum(L, "DECLARE_FRIEND", -1061902145);
    pRegisterEnum(L, "ALLY", -890731962);
    EnumEnd(L);

    EnumStart(L, "DiplomacyResponseTypes");
    pRegisterEnum(L, "NONE", 0);
    pRegisterEnum(L, "INITIAL", 2124225610);
    pRegisterEnum(L, "ACKNOWLEDGE", -889253693);
    pRegisterEnum(L, "POSITIVE", 1932720086);
    pRegisterEnum(L, "NEGATIVE", 373588173);
    EnumEnd(L);

    EnumStart(L, "DiplomacyRelationshipTypes");
    pRegisterEnum(L, "ALLIED", 1158438366);
    pRegisterEnum(L, "FRIENDSHIP", -2041297249);
    pRegisterEnum(L, "DENOUNCED", 345285035);
    EnumEnd(L);

    EnumStart(L, "CivilizationLevelTypes");
    pRegisterEnum(L, "NO_CIVILIZATION_LEVEL", -1);
    pRegisterEnum(L, "CIVILIZATION_LEVEL_TRIBE", -648418268);
    pRegisterEnum(L, "CIVILIZATION_LEVEL_CITY_STATE", -1034456971);
    pRegisterEnum(L, "CIVILIZATION_LEVEL_FULL_CIV", 624367792);
    pRegisterEnum(L, "CIVILIZATION_LEVEL_FREE_CITIES", 82227360);
    EnumEnd(L);

    EnumStart(L, "ReportingStatusTypes");
    pRegisterEnum(L, "DEFAULT", 103780558);
    pRegisterEnum(L, "GOSSIP", -552441153);
    EnumEnd(L);

    EnumStart(L, "QueueInsertMode");
    pRegisterEnum(L, "EXCLUSIVE", 0);
    pRegisterEnum(L, "PREPEND", 1);
    pRegisterEnum(L, "APPEND", 2);
    EnumEnd(L);

    EnumStart(L, "WarTypes");
    pRegisterEnum(L, "NO_WAR", -1);
    pRegisterEnum(L, "SURPRISE_WAR", 1133958949);
    pRegisterEnum(L, "FORMAL_WAR", 1941490022);
    pRegisterEnum(L, "HOLY_WAR", 166064814);
    pRegisterEnum(L, "RECONQUEST_WAR", 1970445516);
    pRegisterEnum(L, "LIBERATION_WAR", -566258);
    pRegisterEnum(L, "DEFENSIVE_PACT", -82274681);
    pRegisterEnum(L, "JOINT_WAR", 490727785);
    pRegisterEnum(L, "SUZERAIN_WAR", 1348783716);
    pRegisterEnum(L, "PROTECTORATE_WAR", 290135188);
    pRegisterEnum(L, "COLONIAL_WAR", 567508968);
    pRegisterEnum(L, "TERRITORIAL_WAR", 1167699519);
    pRegisterEnum(L, "GOLDEN_AGE_WAR", -682098451);
    pRegisterEnum(L, "WAR_OF_RETRIBUTION", 954940652);
    pRegisterEnum(L, "IDEOLOGICAL_WAR", -1420171028);
    EnumEnd(L);

    EnumStart(L, "DiplomaticStates");
    pRegisterEnum(L, "ALLIED", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_ALLIED")));
    pRegisterEnum(L, "DECLARED_FRIEND", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_DECLARED_FRIEND")));
    pRegisterEnum(L, "FRIENDLY", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_FRIENDLY")));
    pRegisterEnum(L, "NEUTRAL", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_NEUTRAL")));
    pRegisterEnum(L, "UNFRIENDLY", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_UNFRIENDLY")));
    pRegisterEnum(L, "DENOUNCED", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_DENOUNCED")));
    pRegisterEnum(L, "WAR", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_WAR")));
    pRegisterEnum(L, "NO_INFLUENCE", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_NO_INFLUENCE")));
    pRegisterEnum(L, "INFLUENTIAL", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_INFLUENTIAL")));
    pRegisterEnum(L, "MAX_INFLUENCE", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_MAX_INFLUENCE")));
    pRegisterEnum(L, "WAR_WITH_MINOR", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_WAR_WITH_MINOR")));
    pRegisterEnum(L, "AWARE", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_AWARE")));
    pRegisterEnum(L, "PATRON", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_PATRON")));
    pRegisterEnum(L, "PROTECTOR", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_PROTECTOR")));
    pRegisterEnum(L, "WAR_WITH_MAJOR", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_WAR_WITH_MAJOR")));
    pRegisterEnum(L, "MINOR_MINOR", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_MINOR_MINOR")));
    pRegisterEnum(L, "MINOR_MINOR_WAR", static_cast<int>(Utilities::MakeHash("DIPLO_STATE_MINOR_MINOR_WAR")));
    EnumEnd(L);

    EnumStart(L, "EspionageResultTypes");
    pRegisterEnum(L, "NO_RESULT", -1);
    pRegisterEnum(L, "KILLED", 0);
    pRegisterEnum(L, "CAPTURED", 1);
    pRegisterEnum(L, "FAIL_MUST_ESCAPE", 2);
    pRegisterEnum(L, "FAIL_UNDETECTED", 3);
    pRegisterEnum(L, "SUCCESS_MUST_ESCAPE", 4);
    pRegisterEnum(L, "SUCCESS_UNDETECTED", 5);
    pRegisterEnum(L, "NUM_ESPIONAGE_RESULTS", 6);
    EnumEnd(L);

    EnumStart(L, "WorldBuilderModes");
    pRegisterEnum(L, "INVALID", 0);
    pRegisterEnum(L, "SET_VISIBILITY", -1205062626);
    pRegisterEnum(L, "PLACE_BUILDINGS", 1032161110);
    pRegisterEnum(L, "PLACE_CITIES", -555533967);
    pRegisterEnum(L, "PLACE_CLIFFS", -1811862083);
    pRegisterEnum(L, "PLACE_CONTINENTS", 1637936366);
    pRegisterEnum(L, "PLACE_DISTRICTS", -818468563);
    pRegisterEnum(L, "PLACE_FEATURES", 62733553);
    pRegisterEnum(L, "PLACE_WONDERS", 1364696994);
    pRegisterEnum(L, "PLACE_IMPROVEMENTS", -1804095015);
    pRegisterEnum(L, "PLACE_RESOURCES", 1219680863);
    pRegisterEnum(L, "PLACE_RIVERS", -1325834954);
    pRegisterEnum(L, "PLACE_ROUTES", 896223913);
    pRegisterEnum(L, "PLACE_START_POSITIONS", 666813934);
    pRegisterEnum(L, "PLACE_TERRAIN", -595600634);
    pRegisterEnum(L, "PLACE_TERRAIN_OWNER", -1669482440);
    pRegisterEnum(L, "PLACE_UNITS", 899024715);
    EnumEnd(L);

    EnumStart(L, "WorldBuilderSignals");
    pRegisterEnum(L, "INVALID", 0);
    pRegisterEnum(L, "MODE_CHANGE", -790177521);
    EnumEnd(L);

    EnumStart(L, "ResultFormat");
    pRegisterEnum(L, "SUMMARY", 244475782);
    pRegisterEnum(L, "DETAILED", -1332293475);
    EnumEnd(L);

    EnumStart(L, "PromiseTypes");
    pRegisterEnum(L, "DONT_SETTLE_NEAR_ME", -86028203);
    pRegisterEnum(L, "KEEP_TROOPS_AWAY_FROM_ME", 1176542209);
    pRegisterEnum(L, "DONT_SPY_ON_ME", -1030182756);
    pRegisterEnum(L, "DONT_DIG_UP_MY_ARTIFACTS", 323465375);
    pRegisterEnum(L, "DONT_CONVERT_MY_CITIES", -279009087);
    EnumEnd(L);

    EnumStart(L, "RevealedState");
    pRegisterEnum(L, "HIDDEN", 0);
    pRegisterEnum(L, "REVEALED", 1);
    pRegisterEnum(L, "VISIBLE", 2);
    EnumEnd(L);
    return 0;
}

// Linux XP2 RVA 0x2cb1560
void IEnums::pRegisterEnum(lua_State* L, const char* enumName, const int enumVal) {
    lua_pushinteger(L, enumVal);
    lua_setfield(L, -2, enumName);
}

// Linux XP2 RVA 0x2cb1500
void IEnums::EnumStart(lua_State* L, const char* enumType) {
    lua_getglobal(L, enumType);
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setglobal(L, enumType);
    }
}

// Linux XP2 RVA 0x2cb1590
void IEnums::EnumEnd(lua_State* L) {
    if (L->m_apistack.top + 1 > L->m_apistack.alloc_top)
        L->m_callStack.growApiStack(L, 1);
    lua_pop(L, 1);
}

} // namespace GameCore::Lua

#ifdef _MSC_VER

namespace GameCore::Lua {

void IEnums::RegisterForUI(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

} // namespace GameCore::Lua
#endif

#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::DefinitionTypes {

enum class TypeHash : uint { INVALID = 0, PLAYER = static_cast<uint>(-1759624676), PLAYER_TRAIT = 1930941766, CULTURE = 1980996878, CIVILIZATION = 309302318, LEADER = static_cast<uint>(-85667154), AGENDA = 602599438, TEAM = 227193940, HANDICAP = 204544264, PLAYER_COLOR = static_cast<uint>(-1270513546), TECH = 1339433561, IMPROVEMENT = static_cast<uint>(-767798966), CLIMATE = static_cast<uint>(-95488750), SEA_LEVEL = static_cast<uint>(-2022938822), MAP_SIZE = static_cast<uint>(-1662660792), GAME_SPEED = static_cast<uint>(-824614769), RESOURCE = static_cast<uint>(-2057463899), FLAVOR = static_cast<uint>(-1289614291), UNIT = 366026264, BUILDING = static_cast<uint>(-660405657), PROJECT = static_cast<uint>(-284569333), YIELD = static_cast<uint>(-1309771708), FEATURE = static_cast<uint>(-546474877), ROUTE = 175054134, TERRAIN = 147608148, UNIT_PROMOTION = static_cast<uint>(-2065483967), DISTRICT = 135083828, POLICY = static_cast<uint>(-8766097), GOVERNMENT = 1595183200, WONDER = static_cast<uint>(-2128205823), RELIGION = 697931594, UNITPROMOTIONCLASS = 1068858331, GREATPERSONCLASS = static_cast<uint>(-1599303188), GREATWORKOBJECT = static_cast<uint>(-1630815784), MINORCIVBONUS = 309565028, GOVERNOR = static_cast<uint>(-1467558192), UNITOPERATION = static_cast<uint>(-1681066875), };

} // namespace GameCore::DefinitionTypes

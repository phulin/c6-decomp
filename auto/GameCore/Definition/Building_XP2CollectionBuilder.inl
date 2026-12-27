#pragma once
#include "GameCore/Definition/Building_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Building_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Buildings_XP2";
}
}
namespace GameCore::Definition {
inline const char * Building_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BlocksCoastalFlooding, Bridge, BuildingType, CanalWonder, CostMultiplierPerSeaLevel, "
           "CostMultiplierPerTile, EntertainmentBonusWithPower, NuclearReactor, Pillage, PreventsDrought, "
           "PreventsFloods, RequiredPower, ResourceTypeConvertedToPower FROM Buildings_XP2 ORDER BY rowid";
}
}

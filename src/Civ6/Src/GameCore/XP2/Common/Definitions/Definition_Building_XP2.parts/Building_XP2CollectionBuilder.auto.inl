#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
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

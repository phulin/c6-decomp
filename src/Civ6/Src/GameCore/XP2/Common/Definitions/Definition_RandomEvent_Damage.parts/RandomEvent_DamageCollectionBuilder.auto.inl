#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
namespace GameCore::Definition {
inline const char * RandomEvent_DamageCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Damages";
}
}
namespace GameCore::Definition {
inline const char * RandomEvent_DamageCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CoastalLowlandPercentage, DamageType, ExtraRangePercentage, FalloutDuration, MaxHP, "
           "MaxTurn, MinHP, MinTurn, Percentage, RandomEventType FROM RandomEvent_Damages ORDER BY rowid";
}
}

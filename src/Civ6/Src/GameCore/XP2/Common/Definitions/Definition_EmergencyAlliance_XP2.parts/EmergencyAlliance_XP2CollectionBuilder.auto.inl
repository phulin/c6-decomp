#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
namespace GameCore::Definition {
inline const char * EmergencyAlliance_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Emergencies_XP2";
}
}
namespace GameCore::Definition {
inline const char * EmergencyAlliance_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EmergencyType, Hostile, NoCongress, NoTarget, UIBackgroundPrefix, UIType FROM "
           "Emergencies_XP2 ORDER BY rowid";
}
}

#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
namespace GameCore::Definition {
inline const char * Project_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects_XP2";
}
}
namespace GameCore::Definition {
inline const char * Project_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CreateBuilding, FullyPoweredWhileActive, MaxSimultaneousInstances, ProjectType, "
           "ReligiousPressureModifier, RequiredBuilding, RequiredPowerWhileActive, UnlocksFromEffect FROM "
           "Projects_XP2 ORDER BY rowid";
}
}

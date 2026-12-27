#pragma once
#include "GameCore/Definition/Project_XP2CollectionBuilder.hpp"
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

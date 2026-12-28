#pragma once
#include "GameCore/Definition/BuildingConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BuildingCondition.hpp"
namespace GameCore::Definition {
inline const char * BuildingConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BuildingConditions";
}
}
namespace GameCore::Definition {
inline const char * BuildingConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, UnlocksFromEffect FROM BuildingConditions ORDER BY rowid";
}
}

#pragma once
#include "GameCore/Definition/Resource_ConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
namespace GameCore::Definition {
inline const char * Resource_ConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_Conditions";
}
}
namespace GameCore::Definition {
inline const char * Resource_ConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceType, UnlocksFromEffect FROM Resource_Conditions ORDER BY rowid";
}
}

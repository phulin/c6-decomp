#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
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

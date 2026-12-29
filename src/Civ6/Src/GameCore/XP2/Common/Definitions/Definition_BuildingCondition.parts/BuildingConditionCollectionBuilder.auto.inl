#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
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

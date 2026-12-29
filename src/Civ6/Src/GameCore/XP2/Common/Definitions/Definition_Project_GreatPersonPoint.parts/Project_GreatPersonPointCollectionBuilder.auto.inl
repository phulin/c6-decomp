#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
namespace GameCore::Definition {
inline const char * Project_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Project_GreatPersonPoints";
}
}
namespace GameCore::Definition {
inline const char * Project_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatPersonClassType, PointProgressionModel, PointProgressionParam1, Points, "
           "ProjectType FROM Project_GreatPersonPoints ORDER BY rowid";
}
}

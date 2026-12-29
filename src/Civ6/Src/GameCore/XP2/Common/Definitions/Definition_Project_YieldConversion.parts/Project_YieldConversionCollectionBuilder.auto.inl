#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.h"
namespace GameCore::Definition {
inline const char * Project_YieldConversionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Project_YieldConversions";
}
}
namespace GameCore::Definition {
inline const char * Project_YieldConversionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PercentOfProductionRate, ProjectType, YieldType FROM Project_YieldConversions ORDER BY"
           " rowid";
}
}

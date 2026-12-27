#pragma once
#include "GameCore/Definition/Project_YieldConversionCollectionBuilder.hpp"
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

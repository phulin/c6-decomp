#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Distribution.h"
namespace GameCore::Definition {
inline const char * Resource_DistributionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_Distribution";
}
}
namespace GameCore::Definition {
inline const char * Resource_DistributionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Average, Continents, PercentAdjusted, Plentiful, Scarce FROM Resource_Distribution "
           "ORDER BY rowid";
}
}

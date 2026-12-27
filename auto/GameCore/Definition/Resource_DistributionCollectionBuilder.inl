#pragma once
#include "GameCore/Definition/Resource_DistributionCollectionBuilder.hpp"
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

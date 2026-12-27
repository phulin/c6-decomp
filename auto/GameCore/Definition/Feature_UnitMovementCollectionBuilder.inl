#pragma once
#include "GameCore/Definition/Feature_UnitMovementCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Feature_UnitMovementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_UnitMovements";
}
}
namespace GameCore::Definition {
inline const char * Feature_UnitMovementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowDestination, AllowPassthrough, FeatureType FROM Feature_UnitMovements ORDER BY "
           "rowid";
}
}

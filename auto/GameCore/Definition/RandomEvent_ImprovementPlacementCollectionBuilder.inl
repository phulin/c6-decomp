#pragma once
#include "GameCore/Definition/RandomEvent_ImprovementPlacementCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Improvement_Placements";
}
}
namespace GameCore::Definition {
inline const char * RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, RandomEventType FROM RandomEvent_Improvement_Placements ORDER BY "
           "rowid";
}
}

#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_ImprovementPlacement.h"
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

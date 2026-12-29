#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedImprovement.h"
namespace GameCore::Definition {
inline const char * RandomEvent_PillagedImprovementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_PillagedImprovements";
}
}
namespace GameCore::Definition {
inline const char * RandomEvent_PillagedImprovementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, RandomEventType FROM RandomEvent_PillagedImprovements ORDER BY rowid";
}
}

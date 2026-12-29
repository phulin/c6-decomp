#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
namespace GameCore::Definition {
inline const char * CongressAiChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CongressAiChanges";
}
}
namespace GameCore::Definition {
inline const char * CongressAiChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiscussionType, PseudoYieldType, ResolutionType, Value, YieldType FROM "
           "CongressAiChanges ORDER BY rowid";
}
}

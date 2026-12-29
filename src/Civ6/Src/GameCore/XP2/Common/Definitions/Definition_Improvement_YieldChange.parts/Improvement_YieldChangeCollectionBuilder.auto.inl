#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
namespace GameCore::Definition {
inline const char * Improvement_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_YieldChanges";
}
}
namespace GameCore::Definition {
inline const char * Improvement_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, YieldChange, YieldType FROM Improvement_YieldChanges ORDER BY rowid";
}
}

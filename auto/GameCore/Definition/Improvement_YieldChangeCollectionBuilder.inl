#pragma once
#include "GameCore/Definition/Improvement_YieldChangeCollectionBuilder.hpp"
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

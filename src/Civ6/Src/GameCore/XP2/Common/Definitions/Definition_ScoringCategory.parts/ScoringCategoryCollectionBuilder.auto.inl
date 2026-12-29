#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
namespace GameCore::Definition {
inline const char * ScoringCategoryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ScoringCategories";
}
}
namespace GameCore::Definition {
inline const char * ScoringCategoryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CategoryType, Multiplier, Name FROM ScoringCategories ORDER BY rowid";
}
}

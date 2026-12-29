#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.parts/ScoringCategoryScoringLineItemCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
namespace GameCore::Definition {
inline const char * ScoringCategoryScoringLineItemCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ScoringLineItems as T1 "
           "inner join ScoringCategories as T2 on T2.CategoryType = T1.Category "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ScoringCategoryScoringLineItemCollectionPropertyBuilder::AssignProperty(ScoringCategory * scoringCategory, ScoringLineItemReferenceCollection && scoringLineItemCollection) {
    scoringCategory->SetScoringLineItemCollection(std::move(scoringLineItemCollection));
}
}

#pragma once
#include "GameCore/Definition/ScoringCategoryScoringLineItemCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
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

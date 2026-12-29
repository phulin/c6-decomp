#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItemCategoryReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
namespace GameCore::Definition {
inline const char * ScoringLineItemCategoryReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ScoringCategories as T1 "
           "inner join ScoringLineItems as T2 on T2.Category = T1.CategoryType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ScoringLineItemCategoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::ScoringLineItem * row, const GameCore::Definition::ScoringCategory * value) {
    row->SetCategoryReference(value);
}
}

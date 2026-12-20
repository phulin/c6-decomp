#include "GameCore/Definition/ScoringLineItemCategoryReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Definition/ScoringLineItem.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2320ec0
const char * ScoringLineItemCategoryReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ScoringCategories as T1 "
           "inner join ScoringLineItems as T2 on T2.Category = T1.CategoryType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2320f20
void ScoringLineItemCategoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::ScoringLineItem * row, const GameCore::Definition::ScoringCategory * value) {
    row->SetCategoryReference(value);
}

} // namespace GameCore::Definition

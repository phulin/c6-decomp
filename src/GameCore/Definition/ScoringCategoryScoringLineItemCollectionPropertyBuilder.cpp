#include "GameCore/Definition/ScoringCategoryScoringLineItemCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/scoring_category.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2320b30
const char* ScoringCategoryScoringLineItemCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ScoringLineItems as T1 "
           "inner join ScoringCategories as T2 on T2.CategoryType = T1.Category "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2320bd0
void ScoringCategoryScoringLineItemCollectionPropertyBuilder::AssignProperty(
    ScoringCategory* row, ScoringLineItemReferenceCollection&& value) {
    row->SetScoringLineItemCollection(std::move(value));
}

} // namespace GameCore::Definition

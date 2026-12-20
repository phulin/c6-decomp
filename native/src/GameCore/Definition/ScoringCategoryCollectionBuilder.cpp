#include "GameCore/Definition/ScoringCategoryCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22171c0
GameCore::Definition::ScoringCategory * ScoringCategoryCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<ScoringCategory>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCategoryType(query->GetText(1));
    row->SetMultiplier(query->GetFloat(2));
    row->SetName(query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x2217280
const char * ScoringCategoryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ScoringCategories";
}

// Linux XP2 RVA 0x2217290
const char * ScoringCategoryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CategoryType, Multiplier, Name FROM ScoringCategories ORDER BY rowid";
}

} // namespace GameCore::Definition

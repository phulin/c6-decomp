#include "GameCore/Definition/GovernorPromotionSetCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorPromotionSet.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbf20
GameCore::Definition::GovernorPromotionSet * GovernorPromotionSetCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2237360
    auto* row = new GovernorPromotionSet();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernorPromotion(query->GetText(1));
    row->SetGovernorType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fbfc0
const char * GovernorPromotionSetCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionSets";
}

// Linux XP2 RVA 0x21fbfd0
const char * GovernorPromotionSetCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorPromotion, GovernorType FROM GovernorPromotionSets ORDER BY rowid";
}

} // namespace GameCore::Definition

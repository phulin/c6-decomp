#include "GameCore/Definition/GovernorPromotionConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbbc0
GameCore::Definition::GovernorPromotionCondition * GovernorPromotionConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<GovernorPromotionCondition>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEarliestGameEra(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetGovernorPromotionType(query->GetText(2));
    row->SetIsHiddenWithoutPrereqs(query->GetBool(3));
    return row.release();
}

// Linux XP2 RVA 0x21fbca0
const char * GovernorPromotionConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionConditions";
}

// Linux XP2 RVA 0x21fbcb0
const char * GovernorPromotionConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EarliestGameEra, GovernorPromotionType, HiddenWithoutPrereqs FROM "
           "GovernorPromotionConditions ORDER BY rowid";
}

} // namespace GameCore::Definition

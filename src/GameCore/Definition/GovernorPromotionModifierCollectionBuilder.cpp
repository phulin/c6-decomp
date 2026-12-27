#include "GameCore/Definition/GovernorPromotionModifierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorPromotionModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbd10
GameCore::Definition::GovernorPromotionModifier * GovernorPromotionModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2237180
    auto* row = new GovernorPromotionModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernorPromotionType(query->GetText(1));
    row->SetModifierId(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fbdb0
const char * GovernorPromotionModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionModifiers";
}

// Linux XP2 RVA 0x21fbdc0
const char * GovernorPromotionModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorPromotionType, ModifierId FROM GovernorPromotionModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition

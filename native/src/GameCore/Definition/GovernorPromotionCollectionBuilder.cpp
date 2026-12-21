#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GovernorPromotionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb9c0
GameCore::Definition::GovernorPromotion * GovernorPromotionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236cd0
    auto* row = new GovernorPromotion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBaseAbility(query->GetBool(1));
    row->SetColumn(query->GetInt(2));
    row->SetDescription(query->GetText(3));
    row->SetGovernorPromotionType(query->GetText(4));
    row->SetLevel(query->GetInt(5));
    row->SetName(query->GetText(6));
    return row;
}

// Linux XP2 RVA 0x21fbae0
const char * GovernorPromotionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotions";
}

// Linux XP2 RVA 0x21fbaf0
const char * GovernorPromotionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BaseAbility, Column, Description, GovernorPromotionType, Level, Name FROM "
           "GovernorPromotions ORDER BY rowid";
}

} // namespace GameCore::Definition

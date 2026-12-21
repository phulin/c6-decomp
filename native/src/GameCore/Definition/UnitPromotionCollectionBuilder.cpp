#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/UnitPromotionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221daa0
GameCore::Definition::UnitPromotion * UnitPromotionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22761c0
    auto* row = new UnitPromotion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetColumn(query->GetInt(1));
    row->SetDescription(query->GetText(2));
    row->SetLevel(query->GetInt(3));
    row->SetName(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPromotionClass(nullptr);
    } else {
        row->SetPromotionClass(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSpecialization(nullptr);
    } else {
        row->SetSpecialization(query->GetText(6));
    }
    row->SetUnitPromotionType(query->GetText(7));
    return row;
}

// Linux XP2 RVA 0x221dc20
const char * UnitPromotionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitPromotions";
}

// Linux XP2 RVA 0x221dc30
const char * UnitPromotionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Column, Description, Level, Name, PromotionClass, Specialization, UnitPromotionType "
           "FROM UnitPromotions ORDER BY rowid";
}

} // namespace GameCore::Definition

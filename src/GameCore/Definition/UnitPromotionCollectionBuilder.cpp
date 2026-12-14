#include "GameCore/Definition/UnitPromotionCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/unit_promotion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221daa0
UnitPromotion* UnitPromotionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<UnitPromotion>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetColumn(query->GetInt(1));
    row->SetDescription(query->GetText(2));
    row->SetLevel(query->GetInt(3));
    row->SetName(query->GetText(4));
    row->SetPromotionClass(query->ColumnType(5) == Database::Null ? nullptr : query->GetText(5));
    row->SetSpecialization(query->ColumnType(6) == Database::Null ? nullptr : query->GetText(6));
    row->SetUnitPromotionType(query->GetText(7));
    return row.release();
}

// Linux XP2 RVA 0x221dc20
const char* UnitPromotionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitPromotions";
}

// Linux XP2 RVA 0x221dc30
const char* UnitPromotionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Column, Description, Level, Name, PromotionClass, Specialization, UnitPromotionType "
           "FROM UnitPromotions ORDER BY rowid";
}

} // namespace GameCore::Definition

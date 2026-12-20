#include "GameCore/Definition/Improvement_TourismCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22003b0
GameCore::Definition::Improvement_Tourism * Improvement_TourismCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Improvement_Tourism>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetPrereqCivic(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetPrereqTech(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetScalingFactor(query->GetInt(4));
    row->SetTourismSource(query->GetText(5));
    return row.release();
}

// Linux XP2 RVA 0x22004f0
const char * Improvement_TourismCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_Tourism";
}

// Linux XP2 RVA 0x2200500
const char * Improvement_TourismCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, PrereqCivic, PrereqTech, ScalingFactor, TourismSource FROM "
           "Improvement_Tourism ORDER BY rowid";
}

} // namespace GameCore::Definition

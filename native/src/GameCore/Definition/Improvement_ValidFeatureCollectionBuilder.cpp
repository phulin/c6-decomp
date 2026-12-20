#include "GameCore/Definition/Improvement_ValidFeatureCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22009d0
GameCore::Definition::Improvement_ValidFeature * Improvement_ValidFeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Improvement_ValidFeature>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetImprovementType(query->GetText(2));
    row->SetPrereqCivic(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetPrereqTech(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    return row.release();
}

// Linux XP2 RVA 0x2200af0
const char * Improvement_ValidFeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidFeatures";
}

// Linux XP2 RVA 0x2200b00
const char * Improvement_ValidFeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, ImprovementType, PrereqCivic, PrereqTech FROM Improvement_ValidFeatures "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition

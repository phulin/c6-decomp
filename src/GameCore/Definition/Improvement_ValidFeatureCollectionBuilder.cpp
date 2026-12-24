#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Improvement_ValidFeatureCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22009d0
GameCore::Definition::Improvement_ValidFeature * Improvement_ValidFeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223cae0
    auto* row = new Improvement_ValidFeature();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetImprovementType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(4));
    }
    return row;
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

#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribe_MapConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea950
GameCore::Definition::BarbarianTribe_MapCondition * BarbarianTribe_MapConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222990
    auto* row = new BarbarianTribe_MapCondition();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetFeatureType(nullptr);
    } else {
        row->SetFeatureType(query->GetText(1));
    }
    row->SetIsInvert(query->GetBool(2));
    row->SetMapConditionSetType(query->GetText(3));
    row->SetRange(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceType(nullptr);
    } else {
        row->SetResourceType(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTerrainType(nullptr);
    } else {
        row->SetTerrainType(query->GetText(6));
    }
    return row;
}

// Linux XP2 RVA 0x21eaad0
const char * BarbarianTribe_MapConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_MapConditions";
}

// Linux XP2 RVA 0x21eaae0
const char * BarbarianTribe_MapConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, Invert, MapConditionSetType, Range, ResourceType, TerrainType FROM "
           "BarbarianTribe_MapConditions ORDER BY rowid";
}

} // namespace GameCore::Definition

#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribe_MapConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "au/GameCore/Definition/BarbarianTribe_MapConditionCollectionBuilder.cpp.h"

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





} // namespace GameCore::Definition

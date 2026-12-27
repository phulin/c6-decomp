#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Improvement_ValidTerrainCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "au/GameCore/Definition/Improvement_ValidTerrainCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200d80
GameCore::Definition::Improvement_ValidTerrain * Improvement_ValidTerrainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d100
    auto* row = new Improvement_ValidTerrain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(3));
    }
    row->SetTerrainType(query->GetText(4));
    return row;
}





} // namespace GameCore::Definition

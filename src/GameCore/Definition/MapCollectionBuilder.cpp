#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/MapCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Map.hpp"
#include "au/GameCore/Definition/MapCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201f10
GameCore::Definition::Map * MapCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e600
    auto* row = new Map();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetContinents(query->GetInt(1));
    row->SetDefaultPlayers(query->GetInt(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(3));
    }
    row->SetEstimatedNumCities(query->GetInt(4));
    row->SetFeatureGrainChange(query->GetInt(5));
    row->SetFogTilesPerBarbarianCamp(query->GetInt(6));
    row->SetGridHeight(query->GetInt(7));
    row->SetGridWidth(query->GetInt(8));
    row->SetMapSizeType(query->GetText(9));
    row->SetName(query->GetText(10));
    row->SetNumCitiesPolicyCostMod(query->GetInt(11));
    row->SetNumCitiesTechCostMod(query->GetInt(12));
    row->SetNumCitiesUnhealthPercent(query->GetInt(13));
    row->SetNumNaturalWonders(query->GetInt(14));
    row->SetPlateValue(query->GetInt(15));
    row->SetResearchPercent(query->GetInt(16));
    row->SetTargetNumCities(query->GetInt(17));
    row->SetTerrainGrainChange(query->GetInt(18));
    row->SetUnitNameModifier(query->GetInt(19));
    return row;
}





} // namespace GameCore::Definition

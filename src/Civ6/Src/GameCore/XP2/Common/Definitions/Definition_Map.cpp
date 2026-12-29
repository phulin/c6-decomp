#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Map.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201e50
void Map::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.parts/Map.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class MapGreatPersonClassesReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass> > {
public:
    // XP2 declaration 0x2299880
    static const char * GetPropertySql();
    // XP2 declaration 0x2299940
    static void AssignProperty(GameCore::Definition::Map * map, GameCore::Definition::Map_GreatPersonClassReferenceCollection && greatPersonClassesReference);
};

inline const char * MapGreatPersonClassesReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Map_GreatPersonClasses as T1 "
           "inner join Maps as T2 on T2.MapSizeType = T1.MapSizeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void MapGreatPersonClassesReferencePropertyBuilder::AssignProperty(Map * map, Map_GreatPersonClassReferenceCollection && greatPersonClassesReference) {
    map->SetGreatPersonClassesReference(std::move(greatPersonClassesReference));
}

// Linux XP2 RVA 0x2201e50
void Map::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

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

// Linux XP2 RVA 0x22021e0
void ResolveReferences_MapGreatPersonClassesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MapCollection & rows, const GameCore::Definition::Map_GreatPersonClassCollection & targets) {
    MapGreatPersonClassesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201eb0
void Map::SetMapSizeType(const char * mapSizeType) {
    if (mapSizeType) {
        m_MapSizeType = mapSizeType;
        m_MapSizeTypeHash = GameCore::Utilities::MakeHash(mapSizeType);
    } else {
        m_MapSizeType.Empty();
        m_MapSizeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2201ef0
void Map::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x22021c0
const char * MapCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Maps";
}

// Linux XP2 RVA 0x22021d0
const char * MapCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Continents, DefaultPlayers, Description, EstimatedNumCities, FeatureGrainChange, "
           "FogTilesPerBarbarianCamp, GridHeight, GridWidth, MapSizeType, Name, NumCitiesPolicyCostMod, "
           "NumCitiesTechCostMod, NumCitiesUnhealthPercent, NumNaturalWonders, PlateValue, ResearchPercent, "
           "TargetNumCities, TerrainGrainChange, UnitNameModifier FROM Maps ORDER BY rowid";
}

} // namespace GameCore::Definition

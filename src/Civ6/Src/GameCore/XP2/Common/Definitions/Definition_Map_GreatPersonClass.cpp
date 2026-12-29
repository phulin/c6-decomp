#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299c30
    static const char * GetPropertySql();
    // XP2 declaration 0x2299c60
    static void AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

inline const char * Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join Map_GreatPersonClasses as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map_GreatPersonClass * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetGreatPersonClassReference(value);
}

class Map_GreatPersonClassMapSizeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299c80
    static const char * GetPropertySql();
    // XP2 declaration 0x2299ce0
    static void AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::Map * mapSizeReference);
};

inline const char * Map_GreatPersonClassMapSizeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Maps as T1 "
           "inner join Map_GreatPersonClasses as T2 on T2.MapSizeType = T1.MapSizeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Map_GreatPersonClassMapSizeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map_GreatPersonClass * row, const GameCore::Definition::Map * value) {
    row->SetMapSizeReference(value);
}

// Linux XP2 RVA 0x2202460
Map_GreatPersonClass * Map_GreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e990
    auto* row = new Map_GreatPersonClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatPersonClassType(query->GetText(1));
    row->SetMapSizeType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxWorldInstances(nullptr);
    } else {
        row->SetMaxWorldInstances(query->GetInt(3));
    }
    return row;
}

// Linux XP2 RVA 0x2202590
void ResolveReferences_Map_GreatPersonClassGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Map_GreatPersonClassCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22025a0
void ResolveReferences_Map_GreatPersonClassMapSizeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Map_GreatPersonClassCollection & rows, const GameCore::Definition::MapCollection & targets) {
    Map_GreatPersonClassMapSizeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2202420
void Map_GreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}

// Linux XP2 RVA 0x2202440
void Map_GreatPersonClass::SetMapSizeType(const char * mapSizeType) {
    if (mapSizeType) {
        m_MapSizeType = mapSizeType;
    } else {
        m_MapSizeType.Empty();
    }
}

// Linux XP2 RVA 0x2202570
const char * Map_GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Map_GreatPersonClasses";
}

// Linux XP2 RVA 0x2202580
const char * Map_GreatPersonClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatPersonClassType, MapSizeType, MaxWorldInstances FROM Map_GreatPersonClasses ORDER"
           " BY rowid";
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Route_ValidBuildUnitRouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320a60
    static const char * GetPropertySql();
    // XP2 declaration 0x2320a70
    static void AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Route * routeReference);
};

inline const char * Route_ValidBuildUnitRouteReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Routes as T1 "
           "inner join Route_ValidBuildUnits as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Route_ValidBuildUnitRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ValidBuildUnit * row, const GameCore::Definition::Route * value) {
    row->SetRouteReference(value);
}

class Route_ValidBuildUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320a90
    static const char * GetPropertySql();
    // XP2 declaration 0x2320aa0
    static void AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Unit * unitReference);
};

inline const char * Route_ValidBuildUnitUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Route_ValidBuildUnits as T2 on T2.UnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Route_ValidBuildUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ValidBuildUnit * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

// Linux XP2 RVA 0x2216c40
GameCore::Definition::Route_ValidBuildUnit * Route_ValidBuildUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226d6c0
    auto* row = new Route_ValidBuildUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetRouteType(query->GetText(1));
    row->SetUnitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2211a50
void ResolveReferences_Route_ValidBuildUnitRouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ValidBuildUnitCollection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_ValidBuildUnitRouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a60
void ResolveReferences_Route_ValidBuildUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ValidBuildUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    Route_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216c00
void Route_ValidBuildUnit::SetRouteType(const char * routeType) {
    if (routeType) {
        m_RouteType = routeType;
    } else {
        m_RouteType.Empty();
    }
}

// Linux XP2 RVA 0x2216c20
void Route_ValidBuildUnit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}

// Linux XP2 RVA 0x2216ce0
const char * Route_ValidBuildUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Route_ValidBuildUnits";
}

// Linux XP2 RVA 0x2216cf0
const char * Route_ValidBuildUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RouteType, UnitType FROM Route_ValidBuildUnits ORDER BY rowid";
}

} // namespace GameCore::Definition

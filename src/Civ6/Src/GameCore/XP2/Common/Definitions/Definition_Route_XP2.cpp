#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Route_XP2PrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320ac0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320ae0
    static void AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * Route_XP2PrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Routes_XP2 as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Route_XP2PrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_XP2 * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class Route_XP2RouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_XP2RouteReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320b00
    static const char * GetPropertySql();
    // XP2 declaration 0x2320b10
    static void AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Route * routeReference);
};

inline const char * Route_XP2RouteReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Routes as T1 "
           "inner join Routes_XP2 as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Route_XP2RouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_XP2 * row, const GameCore::Definition::Route * value) {
    row->SetRouteReference(value);
}

// Linux XP2 RVA 0x231e190
const char * Route_XP2::GetTypeName() const {
    return m_RouteType.c_str();
}

// Linux XP2 RVA 0x2216d00
void Route_XP2::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = ::String::Basic(prereqTech);
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2216da0
GameCore::Definition::Route_XP2 * Route_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226d930
    auto* row = new Route_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBuildOnlyWithUnit(query->GetBool(1));
    row->SetBuildWithUnitChargeCost(query->GetInt(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(3));
    }
    row->SetRouteType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x2211a70
void ResolveReferences_Route_XP2PrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_XP2Collection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Route_XP2PrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a80
void ResolveReferences_Route_XP2RouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_XP2Collection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_XP2RouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216d60
void Route_XP2::SetRouteType(const char * routeType) {
    if (routeType) {
        m_RouteType = routeType;
        m_RouteTypeHash = GameCore::Utilities::MakeHash(routeType);
    } else {
        m_RouteType.Empty();
        m_RouteTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2216ea0
const char * Route_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Routes_XP2";
}

// Linux XP2 RVA 0x2216eb0
const char * Route_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildOnlyWithUnit, BuildWithUnitChargeCost, PrereqTech, RouteType FROM Routes_XP2 "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition

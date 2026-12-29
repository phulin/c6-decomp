#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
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

class Route_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23209a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23209c0
    static void AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

inline const char * Route_ResourceCostResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Route_ResourceCosts as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Route_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ResourceCost * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

class Route_ResourceCostRouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23209e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320a40
    static void AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Route * routeReference);
};

inline const char * Route_ResourceCostRouteReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Routes as T1 "
           "inner join Route_ResourceCosts as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Route_ResourceCostRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ResourceCost * row, const GameCore::Definition::Route * value) {
    row->SetRouteReference(value);
}

// Linux XP2 RVA 0x2216b20
GameCore::Definition::Route_ResourceCost * Route_ResourceCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226d440
    auto* row = new Route_ResourceCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildWithUnitCost(query->GetInt(1));
    row->SetResourceType(query->GetText(2));
    row->SetRouteType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2211a30
void ResolveReferences_Route_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ResourceCostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Route_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a40
void ResolveReferences_Route_ResourceCostRouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ResourceCostCollection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_ResourceCostRouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216ae0
void Route_ResourceCost::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Empty();
}

// Linux XP2 RVA 0x2216b00
void Route_ResourceCost::SetRouteType(const char * routeType) {
    if (routeType) m_RouteType = routeType;
    else m_RouteType.Empty();
}

// Linux XP2 RVA 0x2216be0
const char * Route_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Route_ResourceCosts";
}

// Linux XP2 RVA 0x2216bf0
const char * Route_ResourceCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildWithUnitCost, ResourceType, RouteType FROM Route_ResourceCosts ORDER BY rowid";
}

} // namespace GameCore::Definition

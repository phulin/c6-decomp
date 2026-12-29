#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class RoutePrereqEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RoutePrereqEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23205e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320600
    static void AssignProperty(GameCore::Definition::Route * route, const GameCore::Definition::Era * prereqEraReference);
};

inline const char * RoutePrereqEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Routes as T2 on T2.PrereqEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void RoutePrereqEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route * row, const GameCore::Definition::Era * value) {
    row->SetPrereqEraReference(value);
}

class RouteValidBuildUnitsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RouteValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit> > {
public:
    // XP2 declaration 0x2320620
    static const char * GetPropertySql();
    // XP2 declaration 0x23206b0
    static void AssignProperty(GameCore::Definition::Route * route, GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits);
};

inline const char * RouteValidBuildUnitsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Route_ValidBuildUnits as T1 "
           "inner join Routes as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void RouteValidBuildUnitsPropertyBuilder::AssignProperty(Route * route, Route_ValidBuildUnitReferenceCollection && validBuildUnits) {
    route->SetValidBuildUnits(std::move(validBuildUnits));
}

// Linux XP2 RVA 0x2216880
void Route::SetPrereqEra(const char * prereqEra) {
    if (prereqEra) m_PrereqEra = ::String::Basic(prereqEra);
    else m_PrereqEra.Clear();
}

// Linux XP2 RVA 0x2216920
GameCore::Definition::Route * RouteCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226d110
    auto* row = new Route();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetMovementCost(query->GetFloat(2));
    row->SetName(query->GetText(3));
    row->SetIsPlacementRequiresOwnedTile(query->GetBool(4));
    row->SetIsPlacementRequiresRoutePresent(query->GetBool(5));
    row->SetPlacementValue(query->GetInt(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqEra(nullptr);
    } else {
        row->SetPrereqEra(query->GetText(7));
    }
    row->SetRouteType(query->GetText(8));
    row->SetIsSupportsBridges(query->GetBool(9));
    return row;
}

// Linux XP2 RVA 0x2211a10
void ResolveReferences_RoutePrereqEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RouteCollection & rows, const GameCore::Definition::EraCollection & targets) {
    RoutePrereqEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a20
void ResolveReferences_RouteValidBuildUnits(::Database::IDatabaseConnection1 * db, GameCore::Definition::RouteCollection & rows, const GameCore::Definition::Route_ValidBuildUnitCollection & targets) {
    RouteValidBuildUnitsPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216840
void Route::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x2216860
void Route::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x22168e0
void Route::SetRouteType(const char * routeType) {
    if (routeType) {
        m_RouteType = routeType;
        m_RouteTypeHash = GameCore::Utilities::MakeHash(routeType);
    } else {
        m_RouteType.Empty();
        m_RouteTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2216ac0
const char * RouteCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Routes";
}

// Linux XP2 RVA 0x2216ad0
const char * RouteCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, MovementCost, Name, PlacementRequiresOwnedTile, "
           "PlacementRequiresRoutePresent, PlacementValue, PrereqEra, RouteType, SupportsBridges FROM Routes "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition

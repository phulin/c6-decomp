#include "String/BasicT.inl"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Unit.hpp"

// Linux XP2 RVA 0x226d720
void GameCore::Definition::Route_ValidBuildUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2301580
void GameCore::Definition::Route_ValidBuildUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x23206c0
int32 GameCore::Definition::Route_ValidBuildUnit::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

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

// Linux XP2 RVA 0x231e130
void Route_ValidBuildUnit::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2320a80
void Route_ValidBuildUnit::SetRouteReference(const GameCore::Definition::Route * routeReference) { m_RouteReference = routeReference; }

// Linux XP2 RVA 0x2320ab0
void Route_ValidBuildUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }

// Linux XP2 RVA 0x2d992b0
const GameCore::Definition::Unit * Route_ValidBuildUnit::GetUnitReference() const { return m_UnitReference; }

// Linux XP2 RVA 0x2d992c0
const GameCore::Definition::Route * Route_ValidBuildUnit::GetRouteReference() const { return m_RouteReference; }

// Linux XP2 RVA 0x226d6c0
Route_ValidBuildUnit::Route_ValidBuildUnit() = default;

// Linux XP2 RVA 0x22800d0
// Linux XP2 RVA 0x2280100
Route_ValidBuildUnit::~Route_ValidBuildUnit() = default;

} // namespace GameCore::Definition

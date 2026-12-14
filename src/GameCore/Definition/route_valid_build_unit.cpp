#include "GameCore/Definition/route_valid_build_unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216c00
void Route_ValidBuildUnit::SetRouteType(const char* routeType) {
    m_RouteType = routeType ? routeType : "";
}

// Linux XP2 RVA 0x2216c20
void Route_ValidBuildUnit::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
}

// Linux XP2 RVA 0x226d6c0
Route_ValidBuildUnit::Route_ValidBuildUnit() = default;

// Linux XP2 RVA 0x22800d0
// Linux XP2 RVA 0x2280100
Route_ValidBuildUnit::~Route_ValidBuildUnit() = default;

// Linux XP2 RVA 0x231e130
void Route_ValidBuildUnit::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition

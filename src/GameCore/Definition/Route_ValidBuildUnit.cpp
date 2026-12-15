#include "GameCore/Definition/Route_ValidBuildUnit.hpp"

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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x23206c0
    [[nodiscard]] std::int32_t Route_ValidBuildUnit::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226d720
    void Route_ValidBuildUnit::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2301580
    void Route_ValidBuildUnit::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2320a80
    void Route_ValidBuildUnit::SetRouteReference(const Route* routeReference) { m_RouteReference = routeReference; }

    // Linux XP2 RVA 0x2320ab0
    void Route_ValidBuildUnit::SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    // Linux XP2 RVA 0x2d992c0
    [[nodiscard]] const Route* Route_ValidBuildUnit::GetRouteReference() const { return m_RouteReference; }

    // Linux XP2 RVA 0x2d992b0
    [[nodiscard]] const Unit* Route_ValidBuildUnit::GetUnitReference() const { return m_UnitReference; }

}

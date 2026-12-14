#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Route_ValidBuildUnit : public IProperties {
public:
    std::string m_RouteType{};
    std::string m_UnitType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x23206c0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226d720
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2301580
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2320a80
    void SetRouteReference(const Route* routeReference) { m_RouteReference = routeReference; }
    // Linux XP2 RVA 0x2320ab0
    void SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    const Route* m_RouteReference{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x2d992c0
    [[nodiscard]] const Route* GetRouteReference() const { return m_RouteReference; }
    // Linux XP2 RVA 0x2d992b0
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }

    void SetRouteType(const char * routeType);
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x226d6c0
    static void Construct();
    // XP2 declaration 0x22800d0
    // XP2 declaration 0x2280100
    void Destruct();
    // XP2 declaration 0x231e130
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

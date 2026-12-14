#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Route_ValidBuildUnit : public IProperties {
public:
    const Route* m_RouteReference{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x2d992c0
    [[nodiscard]] const Route* GetRouteReference() const { return m_RouteReference; }
    // Linux XP2 RVA 0x2d992b0
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }

public:
    // XP2 declaration 0x2216c00
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x2216c20
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x226d6c0
    static void Construct();
    // XP2 declaration 0x226d720
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22800d0
    // XP2 declaration 0x2280100
    void Destruct();
    // XP2 declaration 0x2301580
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e130
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23206c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2320a80
    void SetRouteReference(const GameCore::Definition::Route * routeReference);
    // XP2 declaration 0x2320ab0
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
};
}

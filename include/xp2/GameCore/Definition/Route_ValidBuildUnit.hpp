#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Route_ValidBuildUnit : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2216c00
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x2216c20
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x226d6c0
    Route_ValidBuildUnit();
    // XP2 declaration 0x226d720
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22800d0
    // XP2 declaration 0x2280100
    virtual ~Route_ValidBuildUnit();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_RouteType;  // 0x18
    String::Basic m_UnitType;  // 0x20
    const GameCore::Definition::Route * m_RouteReference;  // 0x28
    const GameCore::Definition::Unit * m_UnitReference;  // 0x30
};

} // namespace xp2::GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Route_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2189e60
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x2216d00
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2216d60
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x226d930
    Route_XP2();
    // XP2 declaration 0x226d990
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226d9a0
    void SetIsBuildOnlyWithUnit(bool buildOnlyWithUnit);
    // XP2 declaration 0x226d9b0
    void SetBuildWithUnitChargeCost(int32_t buildWithUnitChargeCost);
    // XP2 declaration 0x2280120
    // XP2 declaration 0x2280150
    virtual ~Route_XP2();
    // XP2 declaration 0x23018a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e160
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e190
    const char * GetTypeName() const;
    // XP2 declaration 0x2320ad0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2320af0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2320b20
    void SetRouteReference(const GameCore::Definition::Route * routeReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_RouteTypeHash;  // 0x18
    int32_t m_BuildWithUnitChargeCost;  // 0x1c
    String::Basic m_RouteType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x28
    bool m_BuildOnlyWithUnit;  // 0x38
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x40
    const GameCore::Definition::Route * m_RouteReference;  // 0x48
};

} // namespace xp2::GameCore::Definition

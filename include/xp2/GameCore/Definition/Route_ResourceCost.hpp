#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Route_ResourceCost : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2216ae0
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2216b00
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x226d440
    Route_ResourceCost();
    // XP2 declaration 0x226d4a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226d4b0
    void SetBuildWithUnitCost(int32_t buildWithUnitCost);
    // XP2 declaration 0x2280080
    // XP2 declaration 0x22800b0
    virtual ~Route_ResourceCost();
    // XP2 declaration 0x2301280
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e100
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23209b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23209d0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x2320a50
    void SetRouteReference(const GameCore::Definition::Route * routeReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_BuildWithUnitCost;  // 0x18
    String::Basic m_ResourceType;  // 0x20
    String::Basic m_RouteType;  // 0x28
    const GameCore::Definition::Resource * m_ResourceReference;  // 0x30
    const GameCore::Definition::Route * m_RouteReference;  // 0x38
};

} // namespace xp2::GameCore::Definition

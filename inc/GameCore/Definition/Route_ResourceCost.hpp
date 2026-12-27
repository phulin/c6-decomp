#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Route; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Route_ResourceCost final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_BuildWithUnitCost;
    ::String::Basic m_ResourceType;
    ::String::Basic m_RouteType;
    const GameCore::Definition::Resource * m_ResourceReference;
    const GameCore::Definition::Route * m_RouteReference;
public:
    // XP2 declaration 0x226d440
    Route_ResourceCost() = default;
    // XP2 declaration 0x2280080
    // XP2 declaration 0x22800b0
    virtual ~Route_ResourceCost();
    Route_ResourceCost(const GameCore::Definition::Route_ResourceCost &);
    Route_ResourceCost(GameCore::Definition::Route_ResourceCost &&);
    GameCore::Definition::Route_ResourceCost & operator=(const GameCore::Definition::Route_ResourceCost &);
    GameCore::Definition::Route_ResourceCost & operator=(GameCore::Definition::Route_ResourceCost &&);
    // XP2 declaration 0x23209b0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226d4a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2301280
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2dc5d90
    int32 GetBuildWithUnitCost() const;
    // XP2 declaration 0x226d4b0
    void SetBuildWithUnitCost(int32 buildWithUnitCost);
    const char * GetResourceType() const;
    // XP2 declaration 0x2216ae0
    void SetResourceType(const char * resourceType);
    const char * GetRouteType() const;
    // XP2 declaration 0x2216b00
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x2dc5d80
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x23209d0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x2dc5d70
    const GameCore::Definition::Route * GetRouteReference() const;
    // XP2 declaration 0x2320a50
    void SetRouteReference(const GameCore::Definition::Route * routeReference);
    // XP2 declaration 0x231e100
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

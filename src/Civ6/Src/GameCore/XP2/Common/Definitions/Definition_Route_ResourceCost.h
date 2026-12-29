#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Route; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Route_ResourceCost; }

namespace GameCore::Definition {

class Route_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x2216b20
    static GameCore::Definition::Route_ResourceCost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216be0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216bf0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
namespace GameCore::Definition {
inline void Route_ResourceCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline int32 Route_ResourceCost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Route_ResourceCost::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Route_ResourceCost::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline int32 Route_ResourceCost::GetBuildWithUnitCost() const {
    return m_BuildWithUnitCost;
}
}
namespace GameCore::Definition {
inline void Route_ResourceCost::SetBuildWithUnitCost(int32 buildWithUnitCost) {
    m_BuildWithUnitCost = buildWithUnitCost;
}
}

namespace GameCore::Definition {
inline const Resource * Route_ResourceCost::GetResourceReference() const {
    return m_ResourceReference;
}
}
namespace GameCore::Definition {
inline void Route_ResourceCost::SetResourceReference(const Resource * resourceReference) {
    m_ResourceReference = resourceReference;
}
}
namespace GameCore::Definition {
inline const Route * Route_ResourceCost::GetRouteReference() const {
    return m_RouteReference;
}
}
namespace GameCore::Definition {
inline void Route_ResourceCost::SetRouteReference(const Route * routeReference) {
    m_RouteReference = routeReference;
}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211a30
void ResolveReferences_Route_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ResourceCostCollection & route_ResourceCost, const GameCore::Definition::ResourceCollection & resourceDefinitions);
// XP2 declaration 0x2211a40
void ResolveReferences_Route_ResourceCostRouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ResourceCostCollection & route_ResourceCost, const GameCore::Definition::RouteCollection & routeDefinitions);

} // namespace GameCore::Definition

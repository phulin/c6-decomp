#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
namespace GameCore::Definition {
inline void Route_ResourceCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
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
inline void Route_ResourceCost::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Empty();
}
}
namespace GameCore::Definition {
inline void Route_ResourceCost::SetRouteType(const char * routeType) {
    if (routeType) m_RouteType = routeType;
    else m_RouteType.Empty();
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

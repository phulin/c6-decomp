#include "String/BasicT.inl"
#include "GameCore/Definition/Route_ResourceCost.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e100
void Route_ResourceCost::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x226d440
Route_ResourceCost::Route_ResourceCost() = default;

// Linux XP2 RVA 0x2280080
// Linux XP2 RVA 0x22800b0
Route_ResourceCost::~Route_ResourceCost() = default;

// Linux XP2 RVA 0x23209b0
int32 Route_ResourceCost::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x226d4a0
void Route_ResourceCost::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2301280
void Route_ResourceCost::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2dc5d90
int32 Route_ResourceCost::GetBuildWithUnitCost() const {
    return m_BuildWithUnitCost;
}

// Linux XP2 RVA 0x226d4b0
void Route_ResourceCost::SetBuildWithUnitCost(int32 buildWithUnitCost) {
    m_BuildWithUnitCost = buildWithUnitCost;
}

// Linux XP2 RVA 0x2216ae0
void Route_ResourceCost::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Empty();
}

// Linux XP2 RVA 0x2216b00
void Route_ResourceCost::SetRouteType(const char * routeType) {
    if (routeType) m_RouteType = routeType;
    else m_RouteType.Empty();
}

// Linux XP2 RVA 0x2dc5d80
const Resource * Route_ResourceCost::GetResourceReference() const {
    return m_ResourceReference;
}

// Linux XP2 RVA 0x23209d0
void Route_ResourceCost::SetResourceReference(const Resource * resourceReference) {
    m_ResourceReference = resourceReference;
}

// Linux XP2 RVA 0x2dc5d70
const Route * Route_ResourceCost::GetRouteReference() const {
    return m_RouteReference;
}

// Linux XP2 RVA 0x2320a50
void Route_ResourceCost::SetRouteReference(const Route * routeReference) {
    m_RouteReference = routeReference;
}

} // namespace GameCore::Definition

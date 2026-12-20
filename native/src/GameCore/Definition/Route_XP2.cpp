#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e160
void Route_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e190
const char * Route_XP2::GetTypeName() const {
    return m_RouteType.c_str();
}

// Linux XP2 RVA 0x226d930
Route_XP2::Route_XP2() = default;

// Linux XP2 RVA 0x2280120
// Linux XP2 RVA 0x2280150
Route_XP2::~Route_XP2() = default;

// Linux XP2 RVA 0x2320ad0
int32 Route_XP2::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x226d990
void Route_XP2::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2189e60
uint32 Route_XP2::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x23018a0
void Route_XP2::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2301dd0
uint32 Route_XP2::GetTypeHash() const {
    return m_RouteTypeHash;
}

// Linux XP2 RVA 0x2bceae0
bool Route_XP2::IsBuildOnlyWithUnit() const {
    return m_BuildOnlyWithUnit;
}

// Linux XP2 RVA 0x226d9a0
void Route_XP2::SetIsBuildOnlyWithUnit(bool buildOnlyWithUnit) {
    m_BuildOnlyWithUnit = buildOnlyWithUnit;
}

// Linux XP2 RVA 0x2dc5d40
int32 Route_XP2::GetBuildWithUnitChargeCost() const {
    return m_BuildWithUnitChargeCost;
}

// Linux XP2 RVA 0x226d9b0
void Route_XP2::SetBuildWithUnitChargeCost(int32 buildWithUnitChargeCost) {
    m_BuildWithUnitChargeCost = buildWithUnitChargeCost;
}

// Linux XP2 RVA 0x2216d00
void Route_XP2::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = ::String::Basic(prereqTech);
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2216d60
void Route_XP2::SetRouteType(const char * routeType) {
    if (routeType) m_RouteType = routeType;
    else m_RouteType.Empty();
    m_RouteTypeHash = routeType ? GameCore::Utilities::MakeHash(routeType) : 0;
}

// Linux XP2 RVA 0x2189e50
const Technology * Route_XP2::GetPrereqTechReference() const {
    return m_PrereqTechReference;
}

// Linux XP2 RVA 0x2320af0
void Route_XP2::SetPrereqTechReference(const Technology * prereqTechReference) {
    m_PrereqTechReference = prereqTechReference;
}

// Linux XP2 RVA 0x2320b20
void Route_XP2::SetRouteReference(const Route * routeReference) {
    m_RouteReference = routeReference;
}

} // namespace GameCore::Definition

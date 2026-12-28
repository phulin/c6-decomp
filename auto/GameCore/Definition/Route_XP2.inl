#pragma once
#include "GameCore/Definition/Route_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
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
inline void Route_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline int32 Route_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline uint32 Route_XP2::GetCollectionIndex() const {
    return m_CollectionIndex;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Route_XP2::GetTypeHash() const {
    return m_RouteTypeHash;
}
}
namespace GameCore::Definition {
inline bool Route_XP2::IsBuildOnlyWithUnit() const {
    return m_BuildOnlyWithUnit;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetIsBuildOnlyWithUnit(bool buildOnlyWithUnit) {
    m_BuildOnlyWithUnit = buildOnlyWithUnit;
}
}
namespace GameCore::Definition {
inline int32 Route_XP2::GetBuildWithUnitChargeCost() const {
    return m_BuildWithUnitChargeCost;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetBuildWithUnitChargeCost(int32 buildWithUnitChargeCost) {
    m_BuildWithUnitChargeCost = buildWithUnitChargeCost;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetRouteType(const char * routeType) {
    if (routeType) {
        m_RouteType = routeType;
        m_RouteTypeHash = GameCore::Utilities::MakeHash(routeType);
    } else {
        m_RouteType.Empty();
        m_RouteTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline const Technology * Route_XP2::GetPrereqTechReference() const {
    return m_PrereqTechReference;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetPrereqTechReference(const Technology * prereqTechReference) {
    m_PrereqTechReference = prereqTechReference;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetRouteReference(const Route * routeReference) {
    m_RouteReference = routeReference;
}
}

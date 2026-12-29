#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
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

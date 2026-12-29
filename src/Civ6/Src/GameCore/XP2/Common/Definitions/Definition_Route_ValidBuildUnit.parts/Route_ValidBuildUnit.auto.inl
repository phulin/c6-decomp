#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
inline void GameCore::Definition::Route_ValidBuildUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Route_ValidBuildUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Route_ValidBuildUnit::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline void Route_ValidBuildUnit::SetRouteType(const char * routeType) {
    if (routeType) {
        m_RouteType = routeType;
    } else {
        m_RouteType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Route_ValidBuildUnit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Route_ValidBuildUnit::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Route_ValidBuildUnit::SetRouteReference(const GameCore::Definition::Route * routeReference) { m_RouteReference = routeReference; }
}
namespace GameCore::Definition {
inline void Route_ValidBuildUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * Route_ValidBuildUnit::GetUnitReference() const { return m_UnitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Route * Route_ValidBuildUnit::GetRouteReference() const { return m_RouteReference; }
}
namespace GameCore::Definition {
}

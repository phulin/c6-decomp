#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Route; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Route_ValidBuildUnit final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_RouteType;
    ::String::Basic m_UnitType;
    const GameCore::Definition::Route * m_RouteReference;
    const GameCore::Definition::Unit * m_UnitReference;
public:
    // XP2 declaration 0x226d6c0
    Route_ValidBuildUnit() = default;
    // XP2 declaration 0x22800d0
    // XP2 declaration 0x2280100
    Route_ValidBuildUnit(const GameCore::Definition::Route_ValidBuildUnit &);
    Route_ValidBuildUnit(GameCore::Definition::Route_ValidBuildUnit &&);
    GameCore::Definition::Route_ValidBuildUnit & operator=(const GameCore::Definition::Route_ValidBuildUnit &);
    GameCore::Definition::Route_ValidBuildUnit & operator=(GameCore::Definition::Route_ValidBuildUnit &&);
    // XP2 declaration 0x23206c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226d720
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2301580
    void SetCollectionIndex(uint32 index);
    const char * GetRouteType() const;
    // XP2 declaration 0x2216c00
    void SetRouteType(const char * routeType);
    const char * GetUnitType() const;
    // XP2 declaration 0x2216c20
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2d992c0
    const GameCore::Definition::Route * GetRouteReference() const;
    // XP2 declaration 0x2320a80
    void SetRouteReference(const GameCore::Definition::Route * routeReference);
    // XP2 declaration 0x2d992b0
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2320ab0
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231e130
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Route_ValidBuildUnit; }

namespace GameCore::Definition {

class Route_ValidBuildUnitCollectionBuilder {
public:
    // XP2 declaration 0x2216c40
    static GameCore::Definition::Route_ValidBuildUnit * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216ce0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216cf0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211a50
void ResolveReferences_Route_ValidBuildUnitRouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ValidBuildUnitCollection & route_ValidBuildUnit, const GameCore::Definition::RouteCollection & routeDefinitions);
// XP2 declaration 0x2211a60
void ResolveReferences_Route_ValidBuildUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ValidBuildUnitCollection & route_ValidBuildUnit, const GameCore::Definition::UnitCollection & unitDefinitions);

} // namespace GameCore::Definition

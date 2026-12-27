#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Route; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Route_ValidBuildUnit();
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

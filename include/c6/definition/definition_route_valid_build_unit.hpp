#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ValidBuildUnit
namespace GameCore::Definition {
class Route_ValidBuildUnit : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226d6c0
    Route_ValidBuildUnit();
    // XP2 declaration 0x22800d0
    // XP2 declaration 0x2280100
    virtual ~Route_ValidBuildUnit();  // virtual slot 0
    // No separate body
    Route_ValidBuildUnit(const GameCore::Definition::Route_ValidBuildUnit &);
    // No separate body
    Route_ValidBuildUnit(GameCore::Definition::Route_ValidBuildUnit &&);
    // No separate body
    GameCore::Definition::Route_ValidBuildUnit & operator=(const GameCore::Definition::Route_ValidBuildUnit &);
    // No separate body
    GameCore::Definition::Route_ValidBuildUnit & operator=(GameCore::Definition::Route_ValidBuildUnit &&);
    // XP2 declaration 0x23206c0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226d720
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2301580
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetRouteType() const;
    // XP2 declaration 0x2216c00
    void SetRouteType(const char * routeType);
    // No separate body
    const char * GetUnitType() const;
    // XP2 declaration 0x2216c20
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2d992c0  stock definition
    const GameCore::Definition::Route * GetRouteReference() const;
    // XP2 declaration 0x2320a80
    void SetRouteReference(const GameCore::Definition::Route * routeReference);
    // XP2 declaration 0x2d992b0  stock definition
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2320ab0
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231e130
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_RouteType;  // offset 0x18
    String::Basic m_UnitType;  // offset 0x20
    const GameCore::Definition::Route * m_RouteReference;  // offset 0x28
    const GameCore::Definition::Unit * m_UnitReference;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ValidBuildUnitCollectionBuilder
namespace GameCore::Definition {
class Route_ValidBuildUnitCollectionBuilder {
public:
    // XP2 declaration 0x2216c40
    static GameCore::Definition::Route_ValidBuildUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216ce0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216cf0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder
namespace GameCore::Definition {
class Route_ValidBuildUnitRouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320a60
    static const char * GetPropertySql();
    // XP2 declaration 0x2320a70
    static void AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Route * routeReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder
namespace GameCore::Definition {
class Route_ValidBuildUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320a90
    static const char * GetPropertySql();
    // XP2 declaration 0x2320aa0
    static void AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Unit * unitReference);
};
}
#endif // XP2 scaffold

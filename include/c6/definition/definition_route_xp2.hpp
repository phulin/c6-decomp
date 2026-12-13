#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Route_XP2CollectionBuilder
namespace GameCore::Definition {
class Route_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2216da0
    static GameCore::Definition::Route_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216ea0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216eb0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class Route_XP2PrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320ac0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320ae0
    static void AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_XP2RouteReferencePropertyBuilder
namespace GameCore::Definition {
class Route_XP2RouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_XP2RouteReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320b00
    static const char * GetPropertySql();
    // XP2 declaration 0x2320b10
    static void AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Route * routeReference);
};
}
#endif // XP2 scaffold

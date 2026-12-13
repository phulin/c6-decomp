#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ResourceCostCollectionBuilder
namespace GameCore::Definition {
class Route_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x2216b20
    static GameCore::Definition::Route_ResourceCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216be0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216bf0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder
namespace GameCore::Definition {
class Route_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23209a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23209c0
    static void AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder
namespace GameCore::Definition {
class Route_ResourceCostRouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23209e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320a40
    static void AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Route * routeReference);
};
}
#endif // XP2 scaffold

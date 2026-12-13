#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::RouteCollectionBuilder
namespace GameCore::Definition {
class RouteCollectionBuilder {
public:
    // XP2 declaration 0x2216920
    static GameCore::Definition::Route * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216ac0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216ad0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RoutePrereqEraReferencePropertyBuilder
namespace GameCore::Definition {
class RoutePrereqEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RoutePrereqEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23205e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320600
    static void AssignProperty(GameCore::Definition::Route * route, const GameCore::Definition::Era * prereqEraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RouteValidBuildUnitsPropertyBuilder
namespace GameCore::Definition {
class RouteValidBuildUnitsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RouteValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit> > {
public:
    // XP2 declaration 0x2320620
    static const char * GetPropertySql();
    // XP2 declaration 0x23206b0
    static void AssignProperty(GameCore::Definition::Route * route, GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits);
};
}
#endif // XP2 scaffold

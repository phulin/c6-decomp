#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::StartEraCollectionBuilder
namespace GameCore::Definition {
class StartEraCollectionBuilder {
public:
    // XP2 declaration 0x2218100
    static GameCore::Definition::StartEra * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22183c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22183d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartEraEraReferencePropertyBuilder
namespace GameCore::Definition {
class StartEraEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartEraEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23210c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23210d0
    static void AssignProperty(GameCore::Definition::StartEra * startEra, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold

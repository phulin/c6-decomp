#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ConsumptionCollectionBuilder
namespace GameCore::Definition {
class Resource_ConsumptionCollectionBuilder {
public:
    // XP2 declaration 0x2215b20
    static GameCore::Definition::Resource_Consumption * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215c90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215ca0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder
namespace GameCore::Definition {
class Resource_ConsumptionResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23204b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23204d0
    static void AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Resource * resourceReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder
namespace GameCore::Definition {
class Resource_ConsumptionTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23204f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320500
    static void AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Technology * technologyReference);
};
}
#endif // XP2 scaffold

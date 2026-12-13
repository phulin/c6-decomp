#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Building_XP2BuildingReferencePropertyBuilder
namespace GameCore::Definition {
class Building_XP2BuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_XP2BuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287b40
    static const char * GetPropertySql();
    // XP2 declaration 0x2287b80
    static void AssignProperty(GameCore::Definition::Building_XP2 * building_XP2, const GameCore::Definition::Building * buildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_XP2CollectionBuilder
namespace GameCore::Definition {
class Building_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ee410
    static GameCore::Definition::Building_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee610
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee620
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder
namespace GameCore::Definition {
class Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287ba0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287bb0
    static void AssignProperty(GameCore::Definition::Building_XP2 * building_XP2, const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference);
};
}
#endif // XP2 scaffold

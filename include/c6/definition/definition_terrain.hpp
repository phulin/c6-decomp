#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainCollectionBuilder
namespace GameCore::Definition {
class TerrainCollectionBuilder {
public:
    // XP2 declaration 0x2219c40
    static GameCore::Definition::Terrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219e70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219e80
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder
namespace GameCore::Definition {
class TerrainImprovementAdjacentTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> > {
public:
    // XP2 declaration 0x2322820
    static const char * GetPropertySql();
    // XP2 declaration 0x2322830
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainImprovementCollectionPropertyBuilder
namespace GameCore::Definition {
class TerrainImprovementCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain> > {
public:
    // XP2 declaration 0x2322850
    static const char * GetPropertySql();
    // XP2 declaration 0x23228e0
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder
namespace GameCore::Definition {
class TerrainStartBiasTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> > {
public:
    // XP2 declaration 0x2322bc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322bd0
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainTerrainClassesPropertyBuilder
namespace GameCore::Definition {
class TerrainTerrainClassesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainTerrainClassesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass> > {
public:
    // XP2 declaration 0x2322bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322c80
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::TerrainClassReferenceCollection && terrainClasses);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainValidResourcesPropertyBuilder
namespace GameCore::Definition {
class TerrainValidResourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource> > {
public:
    // XP2 declaration 0x2322f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2322fb0
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::ResourceReferenceCollection && validResources);
};
}
#endif // XP2 scaffold

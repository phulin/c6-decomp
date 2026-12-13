#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder
namespace GameCore::Definition {
class ImprovementAdjacencyYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency> > {
public:
    // XP2 declaration 0x2296c70
    static const char * GetPropertySql();
    // XP2 declaration 0x2296d20
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder
namespace GameCore::Definition {
class ImprovementBonusYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> > {
public:
    // XP2 declaration 0x2297010
    static const char * GetPropertySql();
    // XP2 declaration 0x22970a0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementCollectionBuilder
namespace GameCore::Definition {
class ImprovementCollectionBuilder {
public:
    // XP2 declaration 0x21ff420
    static GameCore::Definition::Improvement * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ffb50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ffb60
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder
namespace GameCore::Definition {
class ImprovementInvalidAdjacentFeaturePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> > {
public:
    // XP2 declaration 0x2297390
    static const char * GetPropertySql();
    // XP2 declaration 0x2297420
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class ImprovementPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2297710
    static const char * GetPropertySql();
    // XP2 declaration 0x2297720
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class ImprovementPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2297740
    static const char * GetPropertySql();
    // XP2 declaration 0x2297750
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementTourismCollectionPropertyBuilder
namespace GameCore::Definition {
class ImprovementTourismCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
public:
    // XP2 declaration 0x2297770
    static const char * GetPropertySql();
    // XP2 declaration 0x2297780
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementTraitReferencePropertyBuilder
namespace GameCore::Definition {
class ImprovementTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22977a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22977b0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Trait * traitReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidAdjacentResourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> > {
public:
    // XP2 declaration 0x22977d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2297860
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidAdjacentTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> > {
public:
    // XP2 declaration 0x2297b50
    static const char * GetPropertySql();
    // XP2 declaration 0x2297be0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidBuildUnitsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit> > {
public:
    // XP2 declaration 0x2297ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2297f60
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidFeaturesPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x2298250
    static const char * GetPropertySql();
    // XP2 declaration 0x2298260
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::FeatureReferenceCollection && validFeatures);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidResourcesPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidResourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> > {
public:
    // XP2 declaration 0x2298280
    static const char * GetPropertySql();
    // XP2 declaration 0x2298310
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidTerrainsPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2298600
    static const char * GetPropertySql();
    // XP2 declaration 0x2298610
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementYieldChangesPropertyBuilder
namespace GameCore::Definition {
class ImprovementYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange> > {
public:
    // XP2 declaration 0x2298630
    static const char * GetPropertySql();
    // XP2 declaration 0x22986c0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder
namespace GameCore::Definition {
class ImprovementYieldFromAppealReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22989b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22989c0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Yield * yieldFromAppealReference);
};
}
#endif // XP2 scaffold

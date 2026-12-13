#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureAddCivicReferencePropertyBuilder
namespace GameCore::Definition {
class FeatureAddCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::FeatureAddCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292990
    static const char * GetPropertySql();
    // XP2 declaration 0x22929c0
    static void AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Civic * addCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureAdjacentFeaturesPropertyBuilder
namespace GameCore::Definition {
class FeatureAdjacentFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x22929e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22929f0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::FeatureReferenceCollection && adjacentFeatures);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureAdjacentTerrainsPropertyBuilder
namespace GameCore::Definition {
class FeatureAdjacentTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2292a10
    static const char * GetPropertySql();
    // XP2 declaration 0x2292a20
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && adjacentTerrains);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureAdjacentYieldsPropertyBuilder
namespace GameCore::Definition {
class FeatureAdjacentYieldsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentYieldsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield> > {
public:
    // XP2 declaration 0x2292a40
    static const char * GetPropertySql();
    // XP2 declaration 0x2292ad0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureCollectionBuilder
namespace GameCore::Definition {
class FeatureCollectionBuilder {
public:
    // XP2 declaration 0x21f8c40
    static GameCore::Definition::Feature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9150
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureFeatureRemoveCollectionPropertyBuilder
namespace GameCore::Definition {
class FeatureFeatureRemoveCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureFeatureRemoveCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove> > {
public:
    // XP2 declaration 0x2292dc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292e50
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder
namespace GameCore::Definition {
class FeatureNotAdjacentTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2293140
    static const char * GetPropertySql();
    // XP2 declaration 0x2293150
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureNotNearFeaturesPropertyBuilder
namespace GameCore::Definition {
class FeatureNotNearFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureNotNearFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x2293170
    static const char * GetPropertySql();
    // XP2 declaration 0x2293180
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::FeatureReferenceCollection && notNearFeatures);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureRemoveTechReferencePropertyBuilder
namespace GameCore::Definition {
class FeatureRemoveTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::FeatureRemoveTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22931a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22931b0
    static void AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Technology * removeTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder
namespace GameCore::Definition {
class FeatureStartBiasFeatureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> > {
public:
    // XP2 declaration 0x22931d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22931e0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureUnitMovementsPropertyBuilder
namespace GameCore::Definition {
class FeatureUnitMovementsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureUnitMovementsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> > {
public:
    // XP2 declaration 0x2293200
    static const char * GetPropertySql();
    // XP2 declaration 0x2293290
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureValidTerrainsPropertyBuilder
namespace GameCore::Definition {
class FeatureValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2293580
    static const char * GetPropertySql();
    // XP2 declaration 0x2293590
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FeatureYieldChangesPropertyBuilder
namespace GameCore::Definition {
class FeatureYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange> > {
public:
    // XP2 declaration 0x22935b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2293640
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges);
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictAdjacencyAppealYieldChangesPropertyBuilder
namespace GameCore::Definition {
class DistrictAdjacencyAppealYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyAppealYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange> > {
public:
    // XP2 declaration 0x228d1e0
    static const char * GetPropertySql();
    // XP2 declaration 0x228d290
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictAdjacencyYieldChangesPropertyBuilder
namespace GameCore::Definition {
class DistrictAdjacencyYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency> > {
public:
    // XP2 declaration 0x228d570
    static const char * GetPropertySql();
    // XP2 declaration 0x228d600
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictAppealHousingChangeReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictAppealHousingChangeReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAppealHousingChangeReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange> > {
public:
    // XP2 declaration 0x228d8f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228d980
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictBuildingCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictBuildingCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x228dc70
    static const char * GetPropertySql();
    // XP2 declaration 0x228dc80
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictCitizenGreatPersonPointsReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictCitizenGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictCitizenGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint> > {
public:
    // XP2 declaration 0x228dca0
    static const char * GetPropertySql();
    // XP2 declaration 0x228dd30
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictCitizenYieldChangesReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictCitizenYieldChangesReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange> > {
public:
    // XP2 declaration 0x228e020
    static const char * GetPropertySql();
    // XP2 declaration 0x228e0b0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictCollectionBuilder
namespace GameCore::Definition {
class DistrictCollectionBuilder {
public:
    // XP2 declaration 0x21f4bb0
    static GameCore::Definition::District * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f51d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f51e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictExclusionReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictExclusionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict> > {
public:
    // XP2 declaration 0x228e3a0
    static const char * GetPropertySql();
    // XP2 declaration 0x228e430
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictGreatPersonPointsReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint> > {
public:
    // XP2 declaration 0x228e720
    static const char * GetPropertySql();
    // XP2 declaration 0x228e7b0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictMutuallyExclusiveDistrictReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict> > {
public:
    // XP2 declaration 0x228eaa0
    static const char * GetPropertySql();
    // XP2 declaration 0x228eb30
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ee20
    static const char * GetPropertySql();
    // XP2 declaration 0x228ee30
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ee50
    static const char * GetPropertySql();
    // XP2 declaration 0x228ee60
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictProjectCollectionPropertyBuilder
namespace GameCore::Definition {
class DistrictProjectCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> > {
public:
    // XP2 declaration 0x228ee80
    static const char * GetPropertySql();
    // XP2 declaration 0x228eec0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ProjectReferenceCollection && projectCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplacedByCollectionPropertyBuilder
namespace GameCore::Definition {
class DistrictReplacedByCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> > {
public:
    // XP2 declaration 0x228f1a0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f230
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacedByCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictReplacesCollectionPropertyBuilder
namespace GameCore::Definition {
class DistrictReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> > {
public:
    // XP2 declaration 0x228f520
    static const char * GetPropertySql();
    // XP2 declaration 0x228f530
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictRequiredFeaturesPropertyBuilder
namespace GameCore::Definition {
class DistrictRequiredFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictRequiredFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x228f550
    static const char * GetPropertySql();
    // XP2 declaration 0x228f560
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder
namespace GameCore::Definition {
class DistrictStartingBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> > {
public:
    // XP2 declaration 0x228f580
    static const char * GetPropertySql();
    // XP2 declaration 0x228f590
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder
namespace GameCore::Definition {
class DistrictTradeRouteYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield> > {
public:
    // XP2 declaration 0x228f5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f640
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictTraitReferencePropertyBuilder
namespace GameCore::Definition {
class DistrictTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228f930
    static const char * GetPropertySql();
    // XP2 declaration 0x228f940
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Trait * traitReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DistrictValidTerrainsPropertyBuilder
namespace GameCore::Definition {
class DistrictValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x228f960
    static const char * GetPropertySql();
    // XP2 declaration 0x228f970
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};
}
#endif // XP2 scaffold

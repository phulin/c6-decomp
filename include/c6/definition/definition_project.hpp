#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectAntecedantProjectCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> > {
public:
    // XP2 declaration 0x229abe0
    static const char * GetPropertySql();
    // XP2 declaration 0x229ac90
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectCollectionBuilder
namespace GameCore::Definition {
class ProjectCollectionBuilder {
public:
    // XP2 declaration 0x2206200
    static GameCore::Definition::Project * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206640
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206650
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint> > {
public:
    // XP2 declaration 0x229af80
    static const char * GetPropertySql();
    // XP2 declaration 0x229b010
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b300
    static const char * GetPropertySql();
    // XP2 declaration 0x229b310
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b330
    static const char * GetPropertySql();
    // XP2 declaration 0x229b340
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::District * prereqDistrictReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectPrereqProjectCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> > {
public:
    // XP2 declaration 0x229b360
    static const char * GetPropertySql();
    // XP2 declaration 0x229b370
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectPrereqResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b390
    static const char * GetPropertySql();
    // XP2 declaration 0x229b3a0
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Resource * prereqResourceReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b3c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b3d0
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectRequiredBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b3f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b400
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * requiredBuildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectVisualBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b420
    static const char * GetPropertySql();
    // XP2 declaration 0x229b430
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * visualBuildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class ProjectYieldConversionsCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion> > {
public:
    // XP2 declaration 0x229b450
    static const char * GetPropertySql();
    // XP2 declaration 0x229b4e0
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference);
};
}
#endif // XP2 scaffold

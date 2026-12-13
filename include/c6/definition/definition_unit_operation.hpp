#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::UnitOperationCollectionBuilder
namespace GameCore::Definition {
class UnitOperationCollectionBuilder {
public:
    // XP2 declaration 0x221d410
    static GameCore::Definition::UnitOperation * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221d800
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221d810
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitOperationPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class UnitOperationPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e60
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitOperationPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class UnitOperationPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324e80
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e90
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitOperationTargetDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class UnitOperationTargetDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationTargetDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324eb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324ec0
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::District * targetDistrictReference);
};
}
#endif // XP2 scaffold

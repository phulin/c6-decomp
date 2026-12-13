#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentCollectionBuilder
namespace GameCore::Definition {
class GovernmentCollectionBuilder {
public:
    // XP2 declaration 0x21fab80
    static GameCore::Definition::Government * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fadf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fae00
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder
namespace GameCore::Definition {
class GovernmentGovernmentSlotsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount> > {
public:
    // XP2 declaration 0x22949a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294a50
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder
namespace GameCore::Definition {
class GovernmentPolicyToUnlockReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294d40
    static const char * GetPropertySql();
    // XP2 declaration 0x2294d50
    static void AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Policy * policyToUnlockReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class GovernmentPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernmentPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294d70
    static const char * GetPropertySql();
    // XP2 declaration 0x2294d80
    static void AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder
namespace GameCore::Definition {
class GovernmentStartingGovernmentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> > {
public:
    // XP2 declaration 0x2294da0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294db0
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
};
}
#endif // XP2 scaffold

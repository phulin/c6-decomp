#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class ResolutionAiChangeCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange> > {
public:
    // XP2 declaration 0x231f4c0
    static const char * GetPropertySql();
    // XP2 declaration 0x231f4d0
    static void AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResolutionCollectionBuilder
namespace GameCore::Definition {
class ResolutionCollectionBuilder {
public:
    // XP2 declaration 0x2214d40
    static GameCore::Definition::Resolution * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215000
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215010
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResolutionEffectsPropertyBuilder
namespace GameCore::Definition {
class ResolutionEffectsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResolutionEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect> > {
public:
    // XP2 declaration 0x231f4f0
    static const char * GetPropertySql();
    // XP2 declaration 0x231f580
    static void AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::ResolutionEffectReferenceCollection && effects);
};
}
#endif // XP2 scaffold

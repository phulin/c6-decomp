#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeedCollectionBuilder
namespace GameCore::Definition {
class GameSpeedCollectionBuilder {
public:
    // XP2 declaration 0x21f9b50
    static GameCore::Definition::GameSpeed * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9ce0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9cf0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder
namespace GameCore::Definition {
class GameSpeedGameSpeedScalingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling> > {
public:
    // XP2 declaration 0x2293a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2293b10
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder
namespace GameCore::Definition {
class GameSpeedGameSpeedTurnCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn> > {
public:
    // XP2 declaration 0x2293e00
    static const char * GetPropertySql();
    // XP2 declaration 0x2293e90
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection);
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder
namespace GameCore::Definition {
class TurnPhaseActiveSegmentPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder> {
public:
    // XP2 declaration 0x2323790
    static const char * GetPropertySql();
    // XP2 declaration 0x2323800
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * activeSegment);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TurnPhaseCollectionBuilder
namespace GameCore::Definition {
class TurnPhaseCollectionBuilder {
public:
    // XP2 declaration 0x221a820
    static GameCore::Definition::TurnPhase * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a9b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a9c0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder
namespace GameCore::Definition {
class TurnPhaseInactiveSegmentPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder> {
public:
    // XP2 declaration 0x2323830
    static const char * GetPropertySql();
    // XP2 declaration 0x2323840
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * inactiveSegment);
};
}
#endif // XP2 scaffold

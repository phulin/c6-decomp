#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggeredTransition
namespace GameCore::Definition {
class DiplomaticTriggeredTransition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222d580
    DiplomaticTriggeredTransition();
    // XP2 declaration 0x227aa30
    // XP2 declaration 0x227aa70
    virtual ~DiplomaticTriggeredTransition();  // virtual slot 0
    // No separate body
    DiplomaticTriggeredTransition(const GameCore::Definition::DiplomaticTriggeredTransition &);
    // No separate body
    DiplomaticTriggeredTransition(GameCore::Definition::DiplomaticTriggeredTransition &&);
    // No separate body
    GameCore::Definition::DiplomaticTriggeredTransition & operator=(const GameCore::Definition::DiplomaticTriggeredTransition &);
    // No separate body
    GameCore::Definition::DiplomaticTriggeredTransition & operator=(GameCore::Definition::DiplomaticTriggeredTransition &&);
    // XP2 declaration 0x228cad0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222d610
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c0cf0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCivilizationLevel() const;
    // XP2 declaration 0x21f3cf0
    void SetCivilizationLevel(const char * civilizationLevel);
    // No separate body
    const char * GetOpponentCivilizationLevel() const;
    // XP2 declaration 0x21f3d10
    void SetOpponentCivilizationLevel(const char * opponentCivilizationLevel);
    // XP2 declaration 0x2096d20
    const char * GetTransitionState() const;
    // XP2 declaration 0x21f3d30
    void SetTransitionState(const char * transitionState);
    // No separate body
    const char * GetTriggerType() const;
    // XP2 declaration 0x21f3d50
    void SetTriggerType(const char * triggerType);
    // XP2 declaration 0x2097210
    const GameCore::Definition::CivilizationLevel * GetCivLevelReference() const;
    // XP2 declaration 0x228caf0
    void SetCivLevelReference(const GameCore::Definition::CivilizationLevel * civLevelReference);
    // XP2 declaration 0x2097230
    const GameCore::Definition::CivilizationLevel * GetOpponentCivLevelReference() const;
    // XP2 declaration 0x228cb20
    void SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
    // XP2 declaration 0x2096d30
    const GameCore::Definition::DiplomaticState * GetTransitionStateReference() const;
    // XP2 declaration 0x228cb50
    void SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference);
    // XP2 declaration 0x2096d40
    const GameCore::Definition::DiplomaticTrigger * GetTriggerReference() const;
    // XP2 declaration 0x228cbd0
    void SetTriggerReference(const GameCore::Definition::DiplomaticTrigger * triggerReference);
    // XP2 declaration 0x231b950
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_CivilizationLevel;  // offset 0x18
    String::Basic m_OpponentCivilizationLevel;  // offset 0x20
    String::Basic m_TransitionState;  // offset 0x28
    String::Basic m_TriggerType;  // offset 0x30
    const GameCore::Definition::CivilizationLevel * m_CivLevelReference;  // offset 0x38
    const GameCore::Definition::CivilizationLevel * m_OpponentCivLevelReference;  // offset 0x40
    const GameCore::Definition::DiplomaticState * m_TransitionStateReference;  // offset 0x48
    const GameCore::Definition::DiplomaticTrigger * m_TriggerReference;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228caa0
    static const char * GetPropertySql();
    // XP2 declaration 0x228cae0
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::CivilizationLevel * civLevelReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggeredTransitionCollectionBuilder
namespace GameCore::Definition {
class DiplomaticTriggeredTransitionCollectionBuilder {
public:
    // XP2 declaration 0x21f3d70
    static GameCore::Definition::DiplomaticTriggeredTransition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3e50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3e60
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cb00
    static const char * GetPropertySql();
    // XP2 declaration 0x228cb10
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cb30
    static const char * GetPropertySql();
    // XP2 declaration 0x228cb40
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticState * transitionStateReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cb60
    static const char * GetPropertySql();
    // XP2 declaration 0x228cbc0
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticTrigger * triggerReference);
};
}
#endif // XP2 scaffold

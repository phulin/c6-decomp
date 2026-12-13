#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStartState
namespace GameCore::Definition {
class DiplomaticStartState : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222c650
    DiplomaticStartState();
    // XP2 declaration 0x227a7e0
    // XP2 declaration 0x227a820
    virtual ~DiplomaticStartState();  // virtual slot 0
    // No separate body
    DiplomaticStartState(const GameCore::Definition::DiplomaticStartState &);
    // No separate body
    DiplomaticStartState(GameCore::Definition::DiplomaticStartState &&);
    // No separate body
    GameCore::Definition::DiplomaticStartState & operator=(const GameCore::Definition::DiplomaticStartState &);
    // No separate body
    GameCore::Definition::DiplomaticStartState & operator=(GameCore::Definition::DiplomaticStartState &&);
    // XP2 declaration 0x228b080
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222c6d0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bf3d0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDiplomaticStateType() const;
    // XP2 declaration 0x21f32b0
    void SetDiplomaticStateType(const char * diplomaticStateType);
    // No separate body
    const char * GetOpponentCivLevel() const;
    // XP2 declaration 0x21f32d0
    void SetOpponentCivLevel(const char * opponentCivLevel);
    // No separate body
    const char * GetPlayerCivLevel() const;
    // XP2 declaration 0x21f32f0
    void SetPlayerCivLevel(const char * playerCivLevel);
    // XP2 declaration 0x2096e70
    const GameCore::Definition::DiplomaticState * GetDiplomaticStateReference() const;
    // XP2 declaration 0x228c130
    void SetDiplomaticStateReference(const GameCore::Definition::DiplomaticState * diplomaticStateReference);
    // XP2 declaration 0x2096e60
    const GameCore::Definition::CivilizationLevel * GetOpponentCivLevelReference() const;
    // XP2 declaration 0x228c1b0
    void SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
    // No separate body
    const GameCore::Definition::CivilizationLevel * GetPlayerCivLevelReference() const;
    // XP2 declaration 0x228c1e0
    void SetPlayerCivLevelReference(const GameCore::Definition::CivilizationLevel * playerCivLevelReference);
    // XP2 declaration 0x231b8a0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_DiplomaticStateType;  // offset 0x18
    String::Basic m_OpponentCivLevel;  // offset 0x20
    String::Basic m_PlayerCivLevel;  // offset 0x28
    const GameCore::Definition::DiplomaticState * m_DiplomaticStateReference;  // offset 0x30
    const GameCore::Definition::CivilizationLevel * m_OpponentCivLevelReference;  // offset 0x38
    const GameCore::Definition::CivilizationLevel * m_PlayerCivLevelReference;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStartStateCollectionBuilder
namespace GameCore::Definition {
class DiplomaticStartStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3310
    static GameCore::Definition::DiplomaticStartState * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f33d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f33e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticStartStateDiplomaticStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c0f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c120
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::DiplomaticState * diplomaticStateReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c140
    static const char * GetPropertySql();
    // XP2 declaration 0x228c1a0
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c1c0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c1d0
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * playerCivLevelReference);
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyGoalText
namespace GameCore::Definition {
class EmergencyGoalText : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2231b10
    EmergencyGoalText();
    // XP2 declaration 0x227b590
    // XP2 declaration 0x227b5f0
    virtual ~EmergencyGoalText();  // virtual slot 0
    // No separate body
    EmergencyGoalText(const GameCore::Definition::EmergencyGoalText &);
    // No separate body
    EmergencyGoalText(GameCore::Definition::EmergencyGoalText &&);
    // No separate body
    GameCore::Definition::EmergencyGoalText & operator=(const GameCore::Definition::EmergencyGoalText &);
    // No separate body
    GameCore::Definition::EmergencyGoalText & operator=(GameCore::Definition::EmergencyGoalText &&);
    // XP2 declaration 0x2290150
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2231c10
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c6900
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c6e30
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bc80
    const char * GetTypeName() const;
    // XP2 declaration 0x272eab0
    const char * GetGoalDescription() const;
    // XP2 declaration 0x21f67a0
    void SetGoalDescription(const char * goalDescription);
    // No separate body
    const char * GetGoalType() const;
    // No separate body
    uint32 GetGoalTypeHash() const;
    // XP2 declaration 0x21f6800
    void SetGoalType(const char * goalType);
    // XP2 declaration 0x272ec80
    const char * GetListGoal() const;
    // XP2 declaration 0x21f6840
    void SetListGoal(const char * listGoal);
    // XP2 declaration 0x272eb10
    const char * GetShortGoalDescription() const;
    // XP2 declaration 0x21f68a0
    void SetShortGoalDescription(const char * shortGoalDescription);
    // XP2 declaration 0x272eb40
    const char * GetShortTargetGoalDescription() const;
    // XP2 declaration 0x21f6900
    void SetShortTargetGoalDescription(const char * shortTargetGoalDescription);
    // XP2 declaration 0x272ecb0
    const char * GetTargetListGoal() const;
    // XP2 declaration 0x21f6960
    void SetTargetListGoal(const char * targetListGoal);
    // XP2 declaration 0x272eae0
    const char * GetTentativeGoalDescription() const;
    // XP2 declaration 0x21f69c0
    void SetTentativeGoalDescription(const char * tentativeGoalDescription);
    // XP2 declaration 0x231bc50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_GoalTypeHash;  // offset 0x18
    String::Basic m_GoalType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_GoalDescription;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ListGoal;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ShortGoalDescription;  // offset 0x48
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ShortTargetGoalDescription;  // offset 0x58
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TargetListGoal;  // offset 0x68
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TentativeGoalDescription;  // offset 0x78
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyGoalTextCollectionBuilder
namespace GameCore::Definition {
class EmergencyGoalTextCollectionBuilder {
public:
    // XP2 declaration 0x21f6a20
    static GameCore::Definition::EmergencyGoalText * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6c20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6c30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

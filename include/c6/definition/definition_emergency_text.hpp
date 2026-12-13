#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyText
namespace GameCore::Definition {
class EmergencyText : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2231fb0
    EmergencyText();
    // XP2 declaration 0x227b6f0
    // XP2 declaration 0x227b750
    virtual ~EmergencyText();  // virtual slot 0
    // No separate body
    EmergencyText(const GameCore::Definition::EmergencyText &);
    // No separate body
    EmergencyText(GameCore::Definition::EmergencyText &&);
    // No separate body
    GameCore::Definition::EmergencyText & operator=(const GameCore::Definition::EmergencyText &);
    // No separate body
    GameCore::Definition::EmergencyText & operator=(GameCore::Definition::EmergencyText &&);
    // XP2 declaration 0x22900c0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22320b0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c7c60
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c8190
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bd90
    const char * GetTypeName() const;
    // XP2 declaration 0x272ea40
    const char * GetDescription() const;
    // XP2 declaration 0x21f7570
    void SetDescription(const char * description);
    // XP2 declaration 0x272ea70
    const char * GetDescriptionShorter() const;
    // XP2 declaration 0x21f75d0
    void SetDescriptionShorter(const char * descriptionShorter);
    // XP2 declaration 0x272ec00
    const char * GetExtraEffects() const;
    // XP2 declaration 0x21f7630
    void SetExtraEffects(const char * extraEffects);
    // No separate body
    const char * GetExtraFailureRewards() const;
    // XP2 declaration 0x21f7690
    void SetExtraFailureRewards(const char * extraFailureRewards);
    // XP2 declaration 0x272ec30
    const char * GetExtraRewards() const;
    // XP2 declaration 0x21f76f0
    void SetExtraRewards(const char * extraRewards);
    // XP2 declaration 0x272ebd0
    const char * GetFlavor() const;
    // XP2 declaration 0x21f7750
    void SetFlavor(const char * flavor);
    // No separate body
    const char * GetType() const;
    // XP2 declaration 0x21f77b0
    void SetType(const char * type);
    // XP2 declaration 0x231bd60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_TypeHash;  // offset 0x18
    String::Basic m_Type;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_DescriptionShorter;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ExtraEffects;  // offset 0x48
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ExtraFailureRewards;  // offset 0x58
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ExtraRewards;  // offset 0x68
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Flavor;  // offset 0x78
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyTextCollectionBuilder
namespace GameCore::Definition {
class EmergencyTextCollectionBuilder {
public:
    // XP2 declaration 0x21f77f0
    static GameCore::Definition::EmergencyText * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f79f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f7a00
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

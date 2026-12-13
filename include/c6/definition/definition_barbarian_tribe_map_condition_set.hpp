#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_MapConditionSet
namespace GameCore::Definition {
class BarbarianTribe_MapConditionSet : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2222b50
    BarbarianTribe_MapConditionSet();
    // XP2 declaration 0x2278a70
    // XP2 declaration 0x2278ab0
    virtual ~BarbarianTribe_MapConditionSet();  // virtual slot 0
    // No separate body
    BarbarianTribe_MapConditionSet(const GameCore::Definition::BarbarianTribe_MapConditionSet &);
    // No separate body
    BarbarianTribe_MapConditionSet(GameCore::Definition::BarbarianTribe_MapConditionSet &&);
    // No separate body
    GameCore::Definition::BarbarianTribe_MapConditionSet & operator=(const GameCore::Definition::BarbarianTribe_MapConditionSet &);
    // No separate body
    GameCore::Definition::BarbarianTribe_MapConditionSet & operator=(GameCore::Definition::BarbarianTribe_MapConditionSet &&);
    // XP2 declaration 0x2283c90
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222bd0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22acf20
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ad450
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231adb0
    const char * GetTypeName() const;
    // No separate body
    const char * GetMapConditionSetType() const;
    // XP2 declaration 0x263d020
    uint32 GetMapConditionSetTypeHash() const;
    // XP2 declaration 0x21eab00
    void SetMapConditionSetType(const char * mapConditionSetType);
    // XP2 declaration 0x263cfe0
    int32 GetPriority() const;
    // XP2 declaration 0x2222be0
    void SetPriority(int32 priority);
    // No separate body
    const char * GetTest() const;
    // No separate body
    uint32 GetTestHash() const;
    // XP2 declaration 0x21eab40
    void SetTest(const char * test);
    // No separate body
    const char * GetTribeType() const;
    // XP2 declaration 0x263cfd0
    uint32 GetTribeTypeHash() const;
    // XP2 declaration 0x21eab80
    void SetTribeType(const char * tribeType);
    // No separate body
    const GameCore::Definition::BarbarianTribe * GetTribeTypeReference() const;
    // XP2 declaration 0x2283cf0
    void SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference);
    // XP2 declaration 0x231ad80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_MapConditionSetTypeHash;  // offset 0x18
    uint32 m_TestHash;  // offset 0x1c
    uint32 m_TribeTypeHash;  // offset 0x20
    int32 m_Priority;  // offset 0x24
    String::Basic m_MapConditionSetType;  // offset 0x28
    String::Basic m_Test;  // offset 0x30
    String::Basic m_TribeType;  // offset 0x38
    const GameCore::Definition::BarbarianTribe * m_TribeTypeReference;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_MapConditionSetCollectionBuilder
namespace GameCore::Definition {
class BarbarianTribe_MapConditionSetCollectionBuilder {
public:
    // XP2 declaration 0x21eabc0
    static GameCore::Definition::BarbarianTribe_MapConditionSet * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eaca0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eacb0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder
namespace GameCore::Definition {
class BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283cb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283ce0
    static void AssignProperty(GameCore::Definition::BarbarianTribe_MapConditionSet * barbarianTribe_MapConditionSet, const GameCore::Definition::BarbarianTribe * tribeTypeReference);
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_Feature
namespace GameCore::Definition {
class RandomEvent_Feature : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2245d80
    RandomEvent_Feature();
    // XP2 declaration 0x227f630
    // XP2 declaration 0x227f660
    virtual ~RandomEvent_Feature();  // virtual slot 0
    // No separate body
    RandomEvent_Feature(const GameCore::Definition::RandomEvent_Feature &);
    // No separate body
    RandomEvent_Feature(GameCore::Definition::RandomEvent_Feature &&);
    // No separate body
    GameCore::Definition::RandomEvent_Feature & operator=(const GameCore::Definition::RandomEvent_Feature &);
    // No separate body
    GameCore::Definition::RandomEvent_Feature & operator=(GameCore::Definition::RandomEvent_Feature &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245de0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9640
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetFeatureType() const;
    // XP2 declaration 0x29749e0  stock definition
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x22090f0
    void SetFeatureType(const char * featureType);
    // No separate body
    const char * GetRandomEventType() const;
    // XP2 declaration 0x29749d0  stock definition
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2209130
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231da80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_FeatureTypeHash;  // offset 0x18
    uint32 m_RandomEventTypeHash;  // offset 0x1c
    String::Basic m_FeatureType;  // offset 0x20
    String::Basic m_RandomEventType;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_FeatureCollectionBuilder
namespace GameCore::Definition {
class RandomEvent_FeatureCollectionBuilder {
public:
    // XP2 declaration 0x2209170
    static GameCore::Definition::RandomEvent_Feature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209210
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209220
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

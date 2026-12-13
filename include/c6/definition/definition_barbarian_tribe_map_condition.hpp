#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_MapCondition
namespace GameCore::Definition {
class BarbarianTribe_MapCondition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2222990
    BarbarianTribe_MapCondition();
    // XP2 declaration 0x2278a10
    // XP2 declaration 0x2278a50
    virtual ~BarbarianTribe_MapCondition();  // virtual slot 0
    // No separate body
    BarbarianTribe_MapCondition(const GameCore::Definition::BarbarianTribe_MapCondition &);
    // No separate body
    BarbarianTribe_MapCondition(GameCore::Definition::BarbarianTribe_MapCondition &&);
    // No separate body
    GameCore::Definition::BarbarianTribe_MapCondition & operator=(const GameCore::Definition::BarbarianTribe_MapCondition &);
    // No separate body
    GameCore::Definition::BarbarianTribe_MapCondition & operator=(GameCore::Definition::BarbarianTribe_MapCondition &&);
    // XP2 declaration 0x2283c20
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222a20
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22acc00
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x263d090
    const char * GetFeatureType() const;
    // XP2 declaration 0x263d0c0
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21ea790
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x263d040
    bool IsInvert() const;
    // XP2 declaration 0x2222a30
    void SetIsInvert(bool invert);
    // No separate body
    const char * GetMapConditionSetType() const;
    // XP2 declaration 0x263d010
    uint32 GetMapConditionSetTypeHash() const;
    // XP2 declaration 0x21ea810
    void SetMapConditionSetType(const char * mapConditionSetType);
    // XP2 declaration 0x263d030
    int32 GetRange() const;
    // XP2 declaration 0x2222a40
    void SetRange(int32 range);
    // XP2 declaration 0x263d0d0
    const char * GetResourceType() const;
    // XP2 declaration 0x263d100
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x21ea850
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x263d050
    const char * GetTerrainType() const;
    // XP2 declaration 0x263d080
    uint32 GetTerrainTypeHash() const;
    // XP2 declaration 0x21ea8d0
    void SetTerrainType(const char * terrainType);
    // No separate body
    const GameCore::Definition::BarbarianTribe_MapConditionSet * GetMapConditionSetTypeReference() const;
    // XP2 declaration 0x2283ca0
    void SetMapConditionSetTypeReference(const GameCore::Definition::BarbarianTribe_MapConditionSet * mapConditionSetTypeReference);
    // XP2 declaration 0x231ad70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_MapConditionSetTypeHash;  // offset 0x18
    uint32 m_FeatureTypeHash;  // offset 0x1c
    uint32 m_ResourceTypeHash;  // offset 0x20
    uint32 m_TerrainTypeHash;  // offset 0x24
    int32 m_Range;  // offset 0x28
    String::Basic m_MapConditionSetType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_FeatureType;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ResourceType;  // offset 0x48
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TerrainType;  // offset 0x58
    bool m_Invert : 1;  // offset 0x68
    const GameCore::Definition::BarbarianTribe_MapConditionSet * m_MapConditionSetTypeReference;  // offset 0x70
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_MapConditionCollectionBuilder
namespace GameCore::Definition {
class BarbarianTribe_MapConditionCollectionBuilder {
public:
    // XP2 declaration 0x21ea950
    static GameCore::Definition::BarbarianTribe_MapCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eaad0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eaae0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder
namespace GameCore::Definition {
class BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283c80
    static void AssignProperty(GameCore::Definition::BarbarianTribe_MapCondition * barbarianTribe_MapCondition, const GameCore::Definition::BarbarianTribe_MapConditionSet * mapConditionSetTypeReference);
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceCorporation
namespace GameCore::Definition {
class ResourceCorporation : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226c390
    ResourceCorporation();
    // XP2 declaration 0x227fcc0
    // XP2 declaration 0x227fd00
    virtual ~ResourceCorporation();  // virtual slot 0
    // No separate body
    ResourceCorporation(const GameCore::Definition::ResourceCorporation &);
    // No separate body
    ResourceCorporation(GameCore::Definition::ResourceCorporation &&);
    // No separate body
    GameCore::Definition::ResourceCorporation & operator=(const GameCore::Definition::ResourceCorporation &);
    // No separate body
    GameCore::Definition::ResourceCorporation & operator=(GameCore::Definition::ResourceCorporation &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226c410
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ffa10
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22fff40
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e010
    const char * GetTypeName() const;
    // No separate body
    const char * GetResourceEffect() const;
    // XP2 declaration 0x2215540
    void SetResourceEffect(const char * resourceEffect);
    // XP2 declaration 0x2d98840
    const char * GetResourceEffectTExt() const;
    // XP2 declaration 0x22155a0
    void SetResourceEffectTExt(const char * resourceEffectTExt);
    // No separate body
    const char * GetResourceType() const;
    // No separate body
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x2215600
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x231dfe0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_ResourceTypeHash;  // offset 0x18
    String::Basic m_ResourceType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ResourceEffect;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ResourceEffectTExt;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceCorporationCollectionBuilder
namespace GameCore::Definition {
class ResourceCorporationCollectionBuilder {
public:
    // XP2 declaration 0x2215640
    static GameCore::Definition::ResourceCorporation * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215750
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

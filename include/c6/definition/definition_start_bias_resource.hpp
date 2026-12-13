#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasResource
namespace GameCore::Definition {
class StartBiasResource : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226e790
    StartBiasResource();
    // XP2 declaration 0x22804a0
    // XP2 declaration 0x22804d0
    virtual ~StartBiasResource();  // virtual slot 0
    // No separate body
    StartBiasResource(const GameCore::Definition::StartBiasResource &);
    // No separate body
    StartBiasResource(GameCore::Definition::StartBiasResource &&);
    // No separate body
    GameCore::Definition::StartBiasResource & operator=(const GameCore::Definition::StartBiasResource &);
    // No separate body
    GameCore::Definition::StartBiasResource & operator=(GameCore::Definition::StartBiasResource &&);
    // XP2 declaration 0x228a5a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226e7f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23057a0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCivilizationType() const;
    // No separate body
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x2217d40
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x2217d80
    void SetResourceType(const char * resourceType);
    // No separate body
    int32 GetTier() const;
    // XP2 declaration 0x226e800
    void SetTier(int32 tier);
    // No separate body
    const GameCore::Definition::Civilization * GetCivilizationReference() const;
    // XP2 declaration 0x2320ff0
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    // No separate body
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x2321020
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231e480
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CivilizationTypeHash;  // offset 0x18
    int32 m_Tier;  // offset 0x1c
    String::Basic m_CivilizationType;  // offset 0x20
    String::Basic m_ResourceType;  // offset 0x28
    const GameCore::Definition::Civilization * m_CivilizationReference;  // offset 0x30
    const GameCore::Definition::Resource * m_ResourceReference;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasResourceCivilizationReferencePropertyBuilder
namespace GameCore::Definition {
class StartBiasResourceCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasResourceCivilizationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320fd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320fe0
    static void AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Civilization * civilizationReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasResourceCollectionBuilder
namespace GameCore::Definition {
class StartBiasResourceCollectionBuilder {
public:
    // XP2 declaration 0x2217da0
    static GameCore::Definition::StartBiasResource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217e60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217e70
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder
namespace GameCore::Definition {
class StartBiasResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321000
    static const char * GetPropertySql();
    // XP2 declaration 0x2321010
    static void AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Resource * resourceReference);
};
}
#endif // XP2 scaffold

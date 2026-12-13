#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClass
namespace GameCore::Definition {
class HeroClass : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2239920
    HeroClass();
    // XP2 declaration 0x227d1a0
    // XP2 declaration 0x227d210
    virtual ~HeroClass();  // virtual slot 0
    // No separate body
    HeroClass(const GameCore::Definition::HeroClass &);
    // No separate body
    HeroClass(GameCore::Definition::HeroClass &&);
    // No separate body
    GameCore::Definition::HeroClass & operator=(const GameCore::Definition::HeroClass &);
    // No separate body
    GameCore::Definition::HeroClass & operator=(GameCore::Definition::HeroClass &&);
    // XP2 declaration 0x2296a70
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239a40
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e32f0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dca70
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22dcfa0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e32e0
    const char * GetTypeName() const;
    // XP2 declaration 0x265b290
    const char * GetArtifactGreatWorkType() const;
    // XP2 declaration 0x265b000
    uint32 GetArtifactGreatWorkTypeHash() const;
    // XP2 declaration 0x21fe780
    void SetArtifactGreatWorkType(const char * artifactGreatWorkType);
    // No separate body
    const char * GetCreationProjectType() const;
    // XP2 declaration 0x265b140
    uint32 GetCreationProjectTypeHash() const;
    // XP2 declaration 0x21fe800
    void SetCreationProjectType(const char * creationProjectType);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21fe840
    void SetDescription(const char * description);
    // No separate body
    const char * GetDiscoveryMinEraType() const;
    // No separate body
    uint32 GetDiscoveryMinEraTypeHash() const;
    // XP2 declaration 0x21fe860
    void SetDiscoveryMinEraType(const char * discoveryMinEraType);
    // XP2 declaration 0x265b1e0
    const char * GetEpicGreatWorkType() const;
    // XP2 declaration 0x265b280
    uint32 GetEpicGreatWorkTypeHash() const;
    // XP2 declaration 0x21fe8e0
    void SetEpicGreatWorkType(const char * epicGreatWorkType);
    // No separate body
    const char * GetHeroClassType() const;
    // No separate body
    uint32 GetHeroClassTypeHash() const;
    // XP2 declaration 0x21fe960
    void SetHeroClassType(const char * heroClassType);
    // XP2 declaration 0x265a750
    const char * GetName() const;
    // XP2 declaration 0x21fe9a0
    void SetName(const char * name);
    // No separate body
    const char * GetUnitType() const;
    // XP2 declaration 0x2c2c140
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x21fe9c0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x269ed80
    const GameCore::Definition::Era * GetDiscoveryMinEraReference() const;
    // XP2 declaration 0x2296a90
    void SetDiscoveryMinEraReference(const GameCore::Definition::Era * discoveryMinEraReference);
    // XP2 declaration 0x265a6a0
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2296ac0
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231c9e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CreationProjectTypeHash;  // offset 0x18
    uint32 m_HeroClassTypeHash;  // offset 0x1c
    uint32 m_UnitTypeHash;  // offset 0x20
    uint32 m_ArtifactGreatWorkTypeHash;  // offset 0x24
    uint32 m_DiscoveryMinEraTypeHash;  // offset 0x28
    uint32 m_EpicGreatWorkTypeHash;  // offset 0x2c
    String::Basic m_CreationProjectType;  // offset 0x30
    String::Basic m_HeroClassType;  // offset 0x38
    String::Basic m_UnitType;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ArtifactGreatWorkType;  // offset 0x48
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_DiscoveryMinEraType;  // offset 0x58
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_EpicGreatWorkType;  // offset 0x68
    String::Basic m_Description;  // offset 0x78
    String::Basic m_Name;  // offset 0x80
    const GameCore::Definition::Era * m_DiscoveryMinEraReference;  // offset 0x88
    const GameCore::Definition::Unit * m_UnitReference;  // offset 0x90
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassCollectionBuilder
namespace GameCore::Definition {
class HeroClassCollectionBuilder {
public:
    // XP2 declaration 0x21fea00
    static GameCore::Definition::HeroClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21febd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21febe0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder
namespace GameCore::Definition {
class HeroClassDiscoveryMinEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296a40
    static const char * GetPropertySql();
    // XP2 declaration 0x2296a80
    static void AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Era * discoveryMinEraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassUnitReferencePropertyBuilder
namespace GameCore::Definition {
class HeroClassUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296aa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296ab0
    static void AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Unit * unitReference);
};
}
#endif // XP2 scaffold

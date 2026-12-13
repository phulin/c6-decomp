#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork
namespace GameCore::Definition {
class GreatWork : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2238860
    GreatWork();
    // XP2 declaration 0x227cdb0
    // XP2 declaration 0x227ce30
    virtual ~GreatWork();  // virtual slot 0
    // No separate body
    GreatWork(const GameCore::Definition::GreatWork &);
    // No separate body
    GreatWork(GameCore::Definition::GreatWork &&);
    // No separate body
    GameCore::Definition::GreatWork & operator=(const GameCore::Definition::GreatWork &);
    // No separate body
    GameCore::Definition::GreatWork & operator=(GameCore::Definition::GreatWork &&);
    // XP2 declaration 0x2296140
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22389a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x264cd10  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d8840
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d8d70  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c770
    const char * GetTypeName() const;
    // No separate body
    const char * GetAudio() const;
    // XP2 declaration 0x21fd440
    void SetAudio(const char * audio);
    // No separate body
    const char * GetEraType() const;
    // XP2 declaration 0x21fd4a0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2869c90  stock definition
    const char * GetGreatPersonIndividualType() const;
    // XP2 declaration 0x21fd500
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    // XP2 declaration 0x2869ba0  stock definition
    const char * GetGreatWorkObjectType() const;
    // XP2 declaration 0x264cd00  stock definition
    uint32 GetGreatWorkObjectTypeHash() const;
    // XP2 declaration 0x21fd560
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // XP2 declaration 0x242fb70
    const char * GetGreatWorkType() const;
    // XP2 declaration 0x297aa30  stock definition
    uint32 GetGreatWorkTypeHash() const;
    // XP2 declaration 0x21fd5a0
    void SetGreatWorkType(const char * greatWorkType);
    // No separate body
    const char * GetImage() const;
    // XP2 declaration 0x21fd5e0
    void SetImage(const char * image);
    // XP2 declaration 0x264ce80
    const char * GetName() const;
    // XP2 declaration 0x21fd640
    void SetName(const char * name);
    // No separate body
    const char * GetQuote() const;
    // XP2 declaration 0x21fd660
    void SetQuote(const char * quote);
    // XP2 declaration 0x2059310  stock definition
    int32 GetTourism() const;
    // XP2 declaration 0x22389b0
    void SetTourism(int32 tourism);
    // XP2 declaration 0x26d7520
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollection() const;
    // XP2 declaration 0x2296460
    void SetBuildingCollection(GameCore::Definition::BuildingReferenceCollection && buildingCollection);
    // XP2 declaration 0x2059230  stock definition
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2296490
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x20591c0
    const GameCore::Definition::GreatPersonIndividual * GetGreatPersonReference() const;
    // XP2 declaration 0x22964c0
    void SetGreatPersonReference(const GameCore::Definition::GreatPersonIndividual * greatPersonReference);
    // XP2 declaration 0x203b8f0  stock definition
    const GameCore::Definition::GreatWorkObjectType * GetGreatWorkObjectReference() const;
    // XP2 declaration 0x22964f0
    void SetGreatWorkObjectReference(const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference);
    // XP2 declaration 0x20592c0  stock definition
    const GameCore::Definition::GreatWork_YieldChangeReferenceCollection & GetYieldChanges() const;
    // XP2 declaration 0x22967e0
    void SetYieldChanges(GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x231c740
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_GreatWorkObjectTypeHash;  // offset 0x18
    uint32 m_GreatWorkTypeHash;  // offset 0x1c
    int32 m_Tourism;  // offset 0x20
    String::Basic m_GreatWorkObjectType;  // offset 0x28
    String::Basic m_GreatWorkType;  // offset 0x30
    String::Basic m_Name;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Audio;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_EraType;  // offset 0x50
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_GreatPersonIndividualType;  // offset 0x60
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Image;  // offset 0x70
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Quote;  // offset 0x80
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollection;  // offset 0x90
    const GameCore::Definition::Era * m_EraReference;  // offset 0xa8
    const GameCore::Definition::GreatPersonIndividual * m_GreatPersonReference;  // offset 0xb0
    const GameCore::Definition::GreatWorkObjectType * m_GreatWorkObjectReference;  // offset 0xb8
    GameCore::Definition::GreatWork_YieldChangeReferenceCollection m_YieldChanges;  // offset 0xc0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkBuildingCollectionPropertyBuilder
namespace GameCore::Definition {
class GreatWorkBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x2296420
    static const char * GetPropertySql();
    // XP2 declaration 0x2296450
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::BuildingReferenceCollection && buildingCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkCollectionBuilder
namespace GameCore::Definition {
class GreatWorkCollectionBuilder {
public:
    // XP2 declaration 0x21fd6c0
    static GameCore::Definition::GreatWork * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fd8f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fd900
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkEraReferencePropertyBuilder
namespace GameCore::Definition {
class GreatWorkEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296470
    static const char * GetPropertySql();
    // XP2 declaration 0x2296480
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder
namespace GameCore::Definition {
class GreatWorkGreatPersonReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22964a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22964b0
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatPersonIndividual * greatPersonReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkGreatWorkObjectReferencePropertyBuilder
namespace GameCore::Definition {
class GreatWorkGreatWorkObjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkGreatWorkObjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22964d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22964e0
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkYieldChangesPropertyBuilder
namespace GameCore::Definition {
class GreatWorkYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange> > {
public:
    // XP2 declaration 0x2296500
    static const char * GetPropertySql();
    // XP2 declaration 0x2296590
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges);
};
}
#endif // XP2 scaffold

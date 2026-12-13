#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedCivic
namespace GameCore::Definition {
class StartingBoostedCivic : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226f0e0
    StartingBoostedCivic();
    // XP2 declaration 0x2280630
    // XP2 declaration 0x2280660
    virtual ~StartingBoostedCivic();  // virtual slot 0
    // No separate body
    StartingBoostedCivic(const GameCore::Definition::StartingBoostedCivic &);
    // No separate body
    StartingBoostedCivic(GameCore::Definition::StartingBoostedCivic &&);
    // No separate body
    GameCore::Definition::StartingBoostedCivic & operator=(const GameCore::Definition::StartingBoostedCivic &);
    // No separate body
    GameCore::Definition::StartingBoostedCivic & operator=(GameCore::Definition::StartingBoostedCivic &&);
    // XP2 declaration 0x2291740
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226f140
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2307630
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCivic() const;
    // XP2 declaration 0x2218540
    void SetCivic(const char * civic);
    // No separate body
    const char * GetEra() const;
    // XP2 declaration 0x2218560
    void SetEra(const char * era);
    // XP2 declaration 0x2b2c540  stock definition
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x2321110
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // No separate body
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2321140
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x231e620
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_Civic;  // offset 0x18
    String::Basic m_Era;  // offset 0x20
    const GameCore::Definition::Civic * m_CivicReference;  // offset 0x28
    const GameCore::Definition::Era * m_EraReference;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedCivicCivicReferencePropertyBuilder
namespace GameCore::Definition {
class StartingBoostedCivicCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedCivicCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23210f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321100
    static void AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Civic * civicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedCivicCollectionBuilder
namespace GameCore::Definition {
class StartingBoostedCivicCollectionBuilder {
public:
    // XP2 declaration 0x2218580
    static GameCore::Definition::StartingBoostedCivic * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218620
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218630
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder
namespace GameCore::Definition {
class StartingBoostedCivicEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321120
    static const char * GetPropertySql();
    // XP2 declaration 0x2321130
    static void AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold

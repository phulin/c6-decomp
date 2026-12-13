#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedAdjacency
namespace GameCore::Definition {
class ExcludedAdjacency : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2232fb0
    ExcludedAdjacency();
    // XP2 declaration 0x227bb00
    // XP2 declaration 0x227bb30
    virtual ~ExcludedAdjacency();  // virtual slot 0
    // No separate body
    ExcludedAdjacency(const GameCore::Definition::ExcludedAdjacency &);
    // No separate body
    ExcludedAdjacency(GameCore::Definition::ExcludedAdjacency &&);
    // No separate body
    GameCore::Definition::ExcludedAdjacency & operator=(const GameCore::Definition::ExcludedAdjacency &);
    // No separate body
    GameCore::Definition::ExcludedAdjacency & operator=(GameCore::Definition::ExcludedAdjacency &&);
    // XP2 declaration 0x2292820
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2233010
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c9ce0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetTraitType() const;
    // XP2 declaration 0x21f82f0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2a41490  stock definition
    const char * GetYieldChangeId() const;
    // XP2 declaration 0x21f8310
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x2a414b0  stock definition
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x2292840
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x231be90
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_TraitType;  // offset 0x18
    String::Basic m_YieldChangeId;  // offset 0x20
    const GameCore::Definition::Trait * m_TraitReference;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedAdjacencyCollectionBuilder
namespace GameCore::Definition {
class ExcludedAdjacencyCollectionBuilder {
public:
    // XP2 declaration 0x21f8330
    static GameCore::Definition::ExcludedAdjacency * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f83d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f83e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder
namespace GameCore::Definition {
class ExcludedAdjacencyTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22927f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292830
    static void AssignProperty(GameCore::Definition::ExcludedAdjacency * excludedAdjacency, const GameCore::Definition::Trait * traitReference);
};
}
#endif // XP2 scaffold

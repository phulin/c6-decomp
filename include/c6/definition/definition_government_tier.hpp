#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentTier
namespace GameCore::Definition {
class GovernmentTier : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22363d0
    GovernmentTier();
    // XP2 declaration 0x227c650
    // XP2 declaration 0x227c680
    virtual ~GovernmentTier();  // virtual slot 0
    // No separate body
    GovernmentTier(const GameCore::Definition::GovernmentTier &);
    // No separate body
    GovernmentTier(GameCore::Definition::GovernmentTier &&);
    // No separate body
    GameCore::Definition::GovernmentTier & operator=(const GameCore::Definition::GovernmentTier &);
    // No separate body
    GameCore::Definition::GovernmentTier & operator=(GameCore::Definition::GovernmentTier &&);
    // XP2 declaration 0x2284450
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236420
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2a80930  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d3840
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d3d70  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c490
    const char * GetTypeName() const;
    // XP2 declaration 0x285fc50  stock definition
    int32 GetSorting() const;
    // XP2 declaration 0x2236430
    void SetSorting(int32 sorting);
    // No separate body
    const char * GetTierType() const;
    // XP2 declaration 0x2849d00  stock definition
    uint32 GetTierTypeHash() const;
    // XP2 declaration 0x21fb070
    void SetTierType(const char * tierType);
    // XP2 declaration 0x2a81540  stock definition
    const GameCore::Definition::GovernmentReferenceCollection & GetGovernmentsOfTier() const;
    // XP2 declaration 0x2294e10
    void SetGovernmentsOfTier(GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
    // XP2 declaration 0x231c460
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_TierTypeHash;  // offset 0x18
    int32 m_Sorting;  // offset 0x1c
    String::Basic m_TierType;  // offset 0x20
    GameCore::Definition::GovernmentReferenceCollection m_GovernmentsOfTier;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentTierCollectionBuilder
namespace GameCore::Definition {
class GovernmentTierCollectionBuilder {
public:
    // XP2 declaration 0x21fb0b0
    static GameCore::Definition::GovernmentTier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb150
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb160
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder
namespace GameCore::Definition {
class GovernmentTierGovernmentsOfTierPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government> > {
public:
    // XP2 declaration 0x2294dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294e00
    static void AssignProperty(GameCore::Definition::GovernmentTier * governmentTier, GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
};
}
#endif // XP2 scaffold

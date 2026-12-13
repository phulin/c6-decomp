#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe
namespace GameCore::Definition {
class BarbarianTribe : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2221f40
    BarbarianTribe();
    // XP2 declaration 0x2278790
    // XP2 declaration 0x2278840
    virtual ~BarbarianTribe();  // virtual slot 0
    // No separate body
    BarbarianTribe(const GameCore::Definition::BarbarianTribe &);
    // No separate body
    BarbarianTribe(GameCore::Definition::BarbarianTribe &&);
    // No separate body
    GameCore::Definition::BarbarianTribe & operator=(const GameCore::Definition::BarbarianTribe &);
    // No separate body
    GameCore::Definition::BarbarianTribe & operator=(GameCore::Definition::BarbarianTribe &&);
    // XP2 declaration 0x22833a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222100
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x263cf60  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ac0f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ac620
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ad30
    const char * GetTypeName() const;
    // XP2 declaration 0x2829580  stock definition
    int32 GetCityAttackBoldness() const;
    // XP2 declaration 0x2222110
    void SetCityAttackBoldness(int32 cityAttackBoldness);
    // XP2 declaration 0x2829940
    const char * GetCityAttackOperation() const;
    // XP2 declaration 0x21e9990
    void SetCityAttackOperation(const char * cityAttackOperation);
    // XP2 declaration 0x263d460  stock definition
    const char * GetDefenderTag() const;
    // XP2 declaration 0x21e99b0
    void SetDefenderTag(const char * defenderTag);
    // XP2 declaration 0x263cfa0  stock definition
    bool IsIsCoastal() const;
    // XP2 declaration 0x2222120
    void SetIsIsCoastal(bool isCoastal);
    // XP2 declaration 0x263d430  stock definition
    const char * GetMeleeTag() const;
    // XP2 declaration 0x21e99d0
    void SetMeleeTag(const char * meleeTag);
    // No separate body
    const char * GetName() const;
    // XP2 declaration 0x21e99f0
    void SetName(const char * name);
    // XP2 declaration 0x2829450  stock definition
    int32 GetPercentRangedUnits() const;
    // XP2 declaration 0x2222140
    void SetPercentRangedUnits(int32 percentRangedUnits);
    // XP2 declaration 0x2829920
    const char * GetRaidingBehaviorTree() const;
    // XP2 declaration 0x21e9a50
    void SetRaidingBehaviorTree(const char * raidingBehaviorTree);
    // XP2 declaration 0x2829600  stock definition
    int32 GetRaidingBoldness() const;
    // XP2 declaration 0x2222150
    void SetRaidingBoldness(int32 raidingBoldness);
    // XP2 declaration 0x263d440  stock definition
    const char * GetRangedTag() const;
    // XP2 declaration 0x21e9a70
    void SetRangedTag(const char * rangedTag);
    // No separate body
    const char * GetRequiredResource() const;
    // XP2 declaration 0x21e9a90
    void SetRequiredResource(const char * requiredResource);
    // XP2 declaration 0x2832cd0  stock definition
    int32 GetResourceRange() const;
    // XP2 declaration 0x2222160
    void SetResourceRange(int32 resourceRange);
    // XP2 declaration 0x2829790
    const char * GetScoutingBehaviorTree() const;
    // XP2 declaration 0x21e9b00
    void SetScoutingBehaviorTree(const char * scoutingBehaviorTree);
    // XP2 declaration 0x263d450  stock definition
    const char * GetScoutTag() const;
    // XP2 declaration 0x21e9b20
    void SetScoutTag(const char * scoutTag);
    // XP2 declaration 0x263d470  stock definition
    const char * GetSiegeTag() const;
    // XP2 declaration 0x21e9b40
    void SetSiegeTag(const char * siegeTag);
    // XP2 declaration 0x263d480  stock definition
    const char * GetSupportTag() const;
    // XP2 declaration 0x21e9b60
    void SetSupportTag(const char * supportTag);
    // No separate body
    const char * GetTribeType() const;
    // XP2 declaration 0x28298c0  stock definition
    uint32 GetTribeTypeHash() const;
    // XP2 declaration 0x21e9bd0
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x28299c0  stock definition
    int32 GetTurnsToWarriorSpawn() const;
    // XP2 declaration 0x2222170
    void SetTurnsToWarriorSpawn(int32 turnsToWarriorSpawn);
    // XP2 declaration 0x28299b0
    const GameCore::Definition::BarbarianAttackForceReferenceCollection & GetAttackCollection() const;
    // XP2 declaration 0x2283670
    void SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
    // XP2 declaration 0x2832cc0  stock definition
    const GameCore::Definition::Resource * GetRequiredResourceReference() const;
    // XP2 declaration 0x2283790
    void SetRequiredResourceReference(const GameCore::Definition::Resource * requiredResourceReference);
    // XP2 declaration 0x2832fc0  stock definition
    const GameCore::Definition::BarbarianTribeNameReferenceCollection & GetTribeNames() const;
    // XP2 declaration 0x2283a80
    void SetTribeNames(GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames);
    // XP2 declaration 0x231ad00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_TribeTypeHash;  // offset 0x18
    int32 m_CityAttackBoldness;  // offset 0x1c
    int32 m_PercentRangedUnits;  // offset 0x20
    int32 m_RaidingBoldness;  // offset 0x24
    int32 m_ResourceRange;  // offset 0x28
    int32 m_TurnsToWarriorSpawn;  // offset 0x2c
    String::Basic m_CityAttackOperation;  // offset 0x30
    String::Basic m_DefenderTag;  // offset 0x38
    String::Basic m_MeleeTag;  // offset 0x40
    String::Basic m_RaidingBehaviorTree;  // offset 0x48
    String::Basic m_RangedTag;  // offset 0x50
    String::Basic m_ScoutingBehaviorTree;  // offset 0x58
    String::Basic m_ScoutTag;  // offset 0x60
    String::Basic m_SiegeTag;  // offset 0x68
    String::Basic m_TribeType;  // offset 0x70
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Name;  // offset 0x78
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_RequiredResource;  // offset 0x88
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_SupportTag;  // offset 0x98
    bool m_IsCoastal : 1;  // offset 0xa8
    GameCore::Definition::BarbarianAttackForceReferenceCollection m_AttackCollection;  // offset 0xb0
    const GameCore::Definition::Resource * m_RequiredResourceReference;  // offset 0xc8
    GameCore::Definition::BarbarianTribeNameReferenceCollection m_TribeNames;  // offset 0xd0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder
namespace GameCore::Definition {
class BarbarianTribeAttackCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce> > {
public:
    // XP2 declaration 0x2283370
    static const char * GetPropertySql();
    // XP2 declaration 0x2283430
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeCollectionBuilder
namespace GameCore::Definition {
class BarbarianTribeCollectionBuilder {
public:
    // XP2 declaration 0x21e9c10
    static GameCore::Definition::BarbarianTribe * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9f20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9f30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder
namespace GameCore::Definition {
class BarbarianTribeRequiredResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283710
    static const char * GetPropertySql();
    // XP2 declaration 0x2283770
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, const GameCore::Definition::Resource * requiredResourceReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder
namespace GameCore::Definition {
class BarbarianTribeTribeNamesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName> > {
public:
    // XP2 declaration 0x22837a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283830
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames);
};
}
#endif // XP2 scaffold

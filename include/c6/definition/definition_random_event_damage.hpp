#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_Damage
namespace GameCore::Definition {
class RandomEvent_Damage : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2245b00
    RandomEvent_Damage();
    // XP2 declaration 0x227f590
    // XP2 declaration 0x227f5c0
    virtual ~RandomEvent_Damage();  // virtual slot 0
    // No separate body
    RandomEvent_Damage(const GameCore::Definition::RandomEvent_Damage &);
    // No separate body
    RandomEvent_Damage(GameCore::Definition::RandomEvent_Damage &&);
    // No separate body
    GameCore::Definition::RandomEvent_Damage & operator=(const GameCore::Definition::RandomEvent_Damage &);
    // No separate body
    GameCore::Definition::RandomEvent_Damage & operator=(GameCore::Definition::RandomEvent_Damage &&);
    // XP2 declaration 0x229c890
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245b80
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2974aa0  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9040
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2974a80  stock definition
    GameCore::Optional<int> GetCoastalLowlandPercentage() const;
    // XP2 declaration 0x2245b90
    void SetCoastalLowlandPercentage(const GameCore::Optional<int> & coastalLowlandPercentage);
    // No separate body
    const char * GetDamageType() const;
    // XP2 declaration 0x2a133e0  stock definition
    uint32 GetDamageTypeHash() const;
    // XP2 declaration 0x2208ca0
    void SetDamageType(const char * damageType);
    // XP2 declaration 0x2dd94d0  stock definition
    int32 GetExtraRangePercentage() const;
    // XP2 declaration 0x2245ba0
    void SetExtraRangePercentage(int32 extraRangePercentage);
    // XP2 declaration 0x2a134a0  stock definition
    int32 GetFalloutDuration() const;
    // XP2 declaration 0x2245bb0
    void SetFalloutDuration(int32 falloutDuration);
    // XP2 declaration 0x2a13430  stock definition
    int32 GetMaxHP() const;
    // XP2 declaration 0x2245bc0
    void SetMaxHP(int32 maxHP);
    // XP2 declaration 0x2974a50  stock definition
    GameCore::Optional<int> GetMaxTurn() const;
    // XP2 declaration 0x2245bd0
    void SetMaxTurn(const GameCore::Optional<int> & maxTurn);
    // XP2 declaration 0x2a13420  stock definition
    int32 GetMinHP() const;
    // XP2 declaration 0x2245be0
    void SetMinHP(int32 minHP);
    // XP2 declaration 0x2974a30  stock definition
    GameCore::Optional<int> GetMinTurn() const;
    // XP2 declaration 0x2245bf0
    void SetMinTurn(const GameCore::Optional<int> & minTurn);
    // XP2 declaration 0x2974a70  stock definition
    int32 GetPercentage() const;
    // XP2 declaration 0x2245c00
    void SetPercentage(int32 percentage);
    // No separate body
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2a13410  stock definition
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2208ce0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2a13490  stock definition
    const GameCore::Definition::RandomEvent * GetRandomEventReference() const;
    // XP2 declaration 0x229da30
    void SetRandomEventReference(const GameCore::Definition::RandomEvent * randomEventReference);
    // XP2 declaration 0x231da20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_DamageTypeHash;  // offset 0x18
    uint32 m_RandomEventTypeHash;  // offset 0x1c
    int32 m_ExtraRangePercentage;  // offset 0x20
    int32 m_FalloutDuration;  // offset 0x24
    int32 m_MaxHP;  // offset 0x28
    int32 m_MinHP;  // offset 0x2c
    int32 m_Percentage;  // offset 0x30
    GameCore::Optional<int> m_CoastalLowlandPercentage;  // offset 0x34
    GameCore::Optional<int> m_MaxTurn;  // offset 0x3c
    GameCore::Optional<int> m_MinTurn;  // offset 0x44
    String::Basic m_DamageType;  // offset 0x50
    String::Basic m_RandomEventType;  // offset 0x58
    const GameCore::Definition::RandomEvent * m_RandomEventReference;  // offset 0x60
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_DamageCollectionBuilder
namespace GameCore::Definition {
class RandomEvent_DamageCollectionBuilder {
public:
    // XP2 declaration 0x2208d20
    static GameCore::Definition::RandomEvent_Damage * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2208f90
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder
namespace GameCore::Definition {
class RandomEvent_DamageRandomEventReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229d9a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229da20
    static void AssignProperty(GameCore::Definition::RandomEvent_Damage * randomEvent_Damage, const GameCore::Definition::RandomEvent * randomEventReference);
};
}
#endif // XP2 scaffold

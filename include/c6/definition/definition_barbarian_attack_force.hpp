#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianAttackForce
namespace GameCore::Definition {
class BarbarianAttackForce : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2221bc0
    BarbarianAttackForce();
    // XP2 declaration 0x22786f0
    // XP2 declaration 0x2278750
    virtual ~BarbarianAttackForce();  // virtual slot 0
    // No separate body
    BarbarianAttackForce(const GameCore::Definition::BarbarianAttackForce &);
    // No separate body
    BarbarianAttackForce(GameCore::Definition::BarbarianAttackForce &&);
    // No separate body
    GameCore::Definition::BarbarianAttackForce & operator=(const GameCore::Definition::BarbarianAttackForce &);
    // No separate body
    GameCore::Definition::BarbarianAttackForce & operator=(GameCore::Definition::BarbarianAttackForce &&);
    // XP2 declaration 0x2283310
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2221cc0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ab8c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22abdf0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231acf0
    const char * GetTypeName() const;
    // No separate body
    const char * GetAttackForceType() const;
    // No separate body
    uint32 GetAttackForceTypeHash() const;
    // XP2 declaration 0x21e9410
    void SetAttackForceType(const char * attackForceType);
    // No separate body
    const char * GetMaxTargetDifficulty() const;
    // XP2 declaration 0x21e9450
    void SetMaxTargetDifficulty(const char * maxTargetDifficulty);
    // XP2 declaration 0x26b32a0
    const char * GetMeleeTag() const;
    // XP2 declaration 0x21e94b0
    void SetMeleeTag(const char * meleeTag);
    // No separate body
    const char * GetMinTargetDifficulty() const;
    // XP2 declaration 0x21e9510
    void SetMinTargetDifficulty(const char * minTargetDifficulty);
    // XP2 declaration 0x28297d0
    int32 GetNumMeleeUnits() const;
    // XP2 declaration 0x2221cd0
    void SetNumMeleeUnits(int32 numMeleeUnits);
    // XP2 declaration 0x28297e0
    int32 GetNumRangeUnits() const;
    // XP2 declaration 0x2221ce0
    void SetNumRangeUnits(int32 numRangeUnits);
    // XP2 declaration 0x28297f0
    int32 GetNumSiegeUnits() const;
    // XP2 declaration 0x2221cf0
    void SetNumSiegeUnits(int32 numSiegeUnits);
    // XP2 declaration 0x2829800
    int32 GetNumSupportUnits() const;
    // XP2 declaration 0x2221d00
    void SetNumSupportUnits(int32 numSupportUnits);
    // XP2 declaration 0x2829980
    bool IsRaidingForce() const;
    // XP2 declaration 0x2221d10
    void SetIsRaidingForce(bool raidingForce);
    // XP2 declaration 0x26b32d0
    const char * GetRangeTag() const;
    // XP2 declaration 0x21e9570
    void SetRangeTag(const char * rangeTag);
    // XP2 declaration 0x26b3300
    const char * GetSiegeTag() const;
    // XP2 declaration 0x21e95d0
    void SetSiegeTag(const char * siegeTag);
    // XP2 declaration 0x26b35e0
    int32 GetSpawnRate() const;
    // XP2 declaration 0x2221d30
    void SetSpawnRate(int32 spawnRate);
    // XP2 declaration 0x26b3330
    const char * GetSupportTag() const;
    // XP2 declaration 0x21e9630
    void SetSupportTag(const char * supportTag);
    // XP2 declaration 0x28299a0
    const GameCore::Definition::Difficulty * GetMaxDifficultyReference() const;
    // XP2 declaration 0x2283330
    void SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference);
    // XP2 declaration 0x2829990
    const GameCore::Definition::Difficulty * GetMinDifficultyReference() const;
    // XP2 declaration 0x2283360
    void SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference);
    // XP2 declaration 0x231acc0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_AttackForceTypeHash;  // offset 0x18
    int32 m_NumMeleeUnits;  // offset 0x1c
    int32 m_NumRangeUnits;  // offset 0x20
    int32 m_NumSiegeUnits;  // offset 0x24
    int32 m_NumSupportUnits;  // offset 0x28
    int32 m_SpawnRate;  // offset 0x2c
    String::Basic m_AttackForceType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MaxTargetDifficulty;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MeleeTag;  // offset 0x48
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MinTargetDifficulty;  // offset 0x58
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_RangeTag;  // offset 0x68
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_SiegeTag;  // offset 0x78
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_SupportTag;  // offset 0x88
    bool m_RaidingForce : 1;  // offset 0x98
    const GameCore::Definition::Difficulty * m_MaxDifficultyReference;  // offset 0xa0
    const GameCore::Definition::Difficulty * m_MinDifficultyReference;  // offset 0xa8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianAttackForceCollectionBuilder
namespace GameCore::Definition {
class BarbarianAttackForceCollectionBuilder {
public:
    // XP2 declaration 0x21e96a0
    static GameCore::Definition::BarbarianAttackForce * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9950
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9960
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianAttackForceMaxDifficultyReferencePropertyBuilder
namespace GameCore::Definition {
class BarbarianAttackForceMaxDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianAttackForceMaxDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22832e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283320
    static void AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * maxDifficultyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianAttackForceMinDifficultyReferencePropertyBuilder
namespace GameCore::Definition {
class BarbarianAttackForceMinDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianAttackForceMinDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283340
    static const char * GetPropertySql();
    // XP2 declaration 0x2283350
    static void AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * minDifficultyReference);
};
}
#endif // XP2 scaffold

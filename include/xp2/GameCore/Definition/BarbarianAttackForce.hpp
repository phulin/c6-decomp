#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BarbarianAttackForce : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e9410
    void SetAttackForceType(const char * attackForceType);
    // XP2 declaration 0x21e9450
    void SetMaxTargetDifficulty(const char * maxTargetDifficulty);
    // XP2 declaration 0x21e94b0
    void SetMeleeTag(const char * meleeTag);
    // XP2 declaration 0x21e9510
    void SetMinTargetDifficulty(const char * minTargetDifficulty);
    // XP2 declaration 0x21e9570
    void SetRangeTag(const char * rangeTag);
    // XP2 declaration 0x21e95d0
    void SetSiegeTag(const char * siegeTag);
    // XP2 declaration 0x21e9630
    void SetSupportTag(const char * supportTag);
    // XP2 declaration 0x2221bc0
    BarbarianAttackForce();
    // XP2 declaration 0x2221cc0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2221cd0
    void SetNumMeleeUnits(int32_t numMeleeUnits);
    // XP2 declaration 0x2221ce0
    void SetNumRangeUnits(int32_t numRangeUnits);
    // XP2 declaration 0x2221cf0
    void SetNumSiegeUnits(int32_t numSiegeUnits);
    // XP2 declaration 0x2221d00
    void SetNumSupportUnits(int32_t numSupportUnits);
    // XP2 declaration 0x2221d10
    void SetIsRaidingForce(bool raidingForce);
    // XP2 declaration 0x2221d30
    void SetSpawnRate(int32_t spawnRate);
    // XP2 declaration 0x22786f0
    // XP2 declaration 0x2278750
    virtual ~BarbarianAttackForce();
    // XP2 declaration 0x2283310
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2283330
    void SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference);
    // XP2 declaration 0x2283360
    void SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference);
    // XP2 declaration 0x22ab8c0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22abdf0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231acc0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231acf0
    const char * GetTypeName() const;
    // XP2 declaration 0x26b32a0
    const char * GetMeleeTag() const;
    // XP2 declaration 0x26b32d0
    const char * GetRangeTag() const;
    // XP2 declaration 0x26b3300
    const char * GetSiegeTag() const;
    // XP2 declaration 0x26b3330
    const char * GetSupportTag() const;
    // XP2 declaration 0x26b35e0
    int32_t GetSpawnRate() const;
    // XP2 declaration 0x28297d0
    int32_t GetNumMeleeUnits() const;
    // XP2 declaration 0x28297e0
    int32_t GetNumRangeUnits() const;
    // XP2 declaration 0x28297f0
    int32_t GetNumSiegeUnits() const;
    // XP2 declaration 0x2829800
    int32_t GetNumSupportUnits() const;
    // XP2 declaration 0x2829980
    bool IsRaidingForce() const;
    // XP2 declaration 0x2829990
    const GameCore::Definition::Difficulty * GetMinDifficultyReference() const;
    // XP2 declaration 0x28299a0
    const GameCore::Definition::Difficulty * GetMaxDifficultyReference() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_AttackForceTypeHash;  // 0x18
    int32_t m_NumMeleeUnits;  // 0x1c
    int32_t m_NumRangeUnits;  // 0x20
    int32_t m_NumSiegeUnits;  // 0x24
    int32_t m_NumSupportUnits;  // 0x28
    int32_t m_SpawnRate;  // 0x2c
    String::Basic m_AttackForceType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MaxTargetDifficulty;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MeleeTag;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MinTargetDifficulty;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_RangeTag;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_SiegeTag;  // 0x78
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_SupportTag;  // 0x88
    bool m_RaidingForce;  // 0x98
    const GameCore::Definition::Difficulty * m_MaxDifficultyReference;  // 0xa0
    const GameCore::Definition::Difficulty * m_MinDifficultyReference;  // 0xa8
};

} // namespace xp2::GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class BarbarianAttackForce : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2283310
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2221cc0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ab8c0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22abdf0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AttackForceTypeHash; }
    // Linux XP2 RVA 0x28297d0
    [[nodiscard]] std::int32_t GetNumMeleeUnits() const { return m_NumMeleeUnits; }
    // Linux XP2 RVA 0x2221cd0
    void SetNumMeleeUnits(std::int32_t numMeleeUnits) { m_NumMeleeUnits = numMeleeUnits; }
    // Linux XP2 RVA 0x28297e0
    [[nodiscard]] std::int32_t GetNumRangeUnits() const { return m_NumRangeUnits; }
    // Linux XP2 RVA 0x2221ce0
    void SetNumRangeUnits(std::int32_t numRangeUnits) { m_NumRangeUnits = numRangeUnits; }
    // Linux XP2 RVA 0x28297f0
    [[nodiscard]] std::int32_t GetNumSiegeUnits() const { return m_NumSiegeUnits; }
    // Linux XP2 RVA 0x2221cf0
    void SetNumSiegeUnits(std::int32_t numSiegeUnits) { m_NumSiegeUnits = numSiegeUnits; }
    // Linux XP2 RVA 0x2829800
    [[nodiscard]] std::int32_t GetNumSupportUnits() const { return m_NumSupportUnits; }
    // Linux XP2 RVA 0x2221d00
    void SetNumSupportUnits(std::int32_t numSupportUnits) { m_NumSupportUnits = numSupportUnits; }
    // Linux XP2 RVA 0x2829980
    [[nodiscard]] bool IsRaidingForce() const { return m_RaidingForce; }
    // Linux XP2 RVA 0x2221d10
    void SetIsRaidingForce(bool raidingForce) { m_RaidingForce = raidingForce; }
    // Linux XP2 RVA 0x26b35e0
    [[nodiscard]] std::int32_t GetSpawnRate() const { return m_SpawnRate; }
    // Linux XP2 RVA 0x2221d30
    void SetSpawnRate(std::int32_t spawnRate) { m_SpawnRate = spawnRate; }
    // Linux XP2 RVA 0x28299a0
    [[nodiscard]] const Difficulty* GetMaxDifficultyReference() const { return m_MaxDifficultyReference; }
    // Linux XP2 RVA 0x2283330
    void SetMaxDifficultyReference(const Difficulty* maxDifficultyReference) { m_MaxDifficultyReference = maxDifficultyReference; }
    // Linux XP2 RVA 0x2829990
    [[nodiscard]] const Difficulty* GetMinDifficultyReference() const { return m_MinDifficultyReference; }
    // Linux XP2 RVA 0x2283360
    void SetMinDifficultyReference(const Difficulty* minDifficultyReference) { m_MinDifficultyReference = minDifficultyReference; }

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
    BarbarianAttackForce();
    virtual ~BarbarianAttackForce();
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

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_AttackForceTypeHash;  // 0x18
    std::int32_t m_NumMeleeUnits;  // 0x1c
    std::int32_t m_NumRangeUnits;  // 0x20
    std::int32_t m_NumSiegeUnits;  // 0x24
    std::int32_t m_NumSupportUnits;  // 0x28
    std::int32_t m_SpawnRate;  // 0x2c
    std::string m_AttackForceType;  // 0x30
    std::optional<std::string> m_MaxTargetDifficulty;  // 0x38
    std::optional<std::string> m_MeleeTag;  // 0x48
    std::optional<std::string> m_MinTargetDifficulty;  // 0x58
    std::optional<std::string> m_RangeTag;  // 0x68
    std::optional<std::string> m_SiegeTag;  // 0x78
    std::optional<std::string> m_SupportTag;  // 0x88
    bool m_RaidingForce;  // 0x98
    const Difficulty* m_MaxDifficultyReference;  // 0xa0
    const Difficulty* m_MinDifficultyReference;  // 0xa8
};

} // namespace GameCore::Definition

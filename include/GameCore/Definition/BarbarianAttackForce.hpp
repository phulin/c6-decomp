#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class BarbarianAttackForce : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetNumMeleeUnits() const;
    void SetNumMeleeUnits(std::int32_t numMeleeUnits);
    [[nodiscard]] std::int32_t GetNumRangeUnits() const;
    void SetNumRangeUnits(std::int32_t numRangeUnits);
    [[nodiscard]] std::int32_t GetNumSiegeUnits() const;
    void SetNumSiegeUnits(std::int32_t numSiegeUnits);
    [[nodiscard]] std::int32_t GetNumSupportUnits() const;
    void SetNumSupportUnits(std::int32_t numSupportUnits);
    [[nodiscard]] bool IsRaidingForce() const;
    void SetIsRaidingForce(bool raidingForce);
    [[nodiscard]] std::int32_t GetSpawnRate() const;
    void SetSpawnRate(std::int32_t spawnRate);
    [[nodiscard]] const Difficulty* GetMaxDifficultyReference() const;
    void SetMaxDifficultyReference(const Difficulty* maxDifficultyReference);
    [[nodiscard]] const Difficulty* GetMinDifficultyReference() const;
    void SetMinDifficultyReference(const Difficulty* minDifficultyReference);

    void SetAttackForceType(const char * attackForceType);
    void SetMaxTargetDifficulty(const char * maxTargetDifficulty);
    void SetMeleeTag(const char * meleeTag);
    void SetMinTargetDifficulty(const char * minTargetDifficulty);
    void SetRangeTag(const char * rangeTag);
    void SetSiegeTag(const char * siegeTag);
    void SetSupportTag(const char * supportTag);
    BarbarianAttackForce();
    virtual ~BarbarianAttackForce();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetMeleeTag() const;
    const char * GetRangeTag() const;
    const char * GetSiegeTag() const;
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

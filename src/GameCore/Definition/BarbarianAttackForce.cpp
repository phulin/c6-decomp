#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9410
void BarbarianAttackForce::SetAttackForceType(const char* attackForceType) {
    m_AttackForceType = attackForceType ? attackForceType : "";
    m_AttackForceTypeHash = attackForceType ? GameCore::Utilities::MakeHash(attackForceType) : 0;
}

// Linux XP2 RVA 0x21e9450
void BarbarianAttackForce::SetMaxTargetDifficulty(const char* maxTargetDifficulty) {
    if (maxTargetDifficulty) m_MaxTargetDifficulty = maxTargetDifficulty;
    else m_MaxTargetDifficulty.reset();
}

// Linux XP2 RVA 0x21e94b0
void BarbarianAttackForce::SetMeleeTag(const char* meleeTag) {
    if (meleeTag) m_MeleeTag = meleeTag;
    else m_MeleeTag.reset();
}

// Linux XP2 RVA 0x21e9510
void BarbarianAttackForce::SetMinTargetDifficulty(const char* minTargetDifficulty) {
    if (minTargetDifficulty) m_MinTargetDifficulty = minTargetDifficulty;
    else m_MinTargetDifficulty.reset();
}

// Linux XP2 RVA 0x21e9570
void BarbarianAttackForce::SetRangeTag(const char* rangeTag) {
    if (rangeTag) m_RangeTag = rangeTag;
    else m_RangeTag.reset();
}

// Linux XP2 RVA 0x21e95d0
void BarbarianAttackForce::SetSiegeTag(const char* siegeTag) {
    if (siegeTag) m_SiegeTag = siegeTag;
    else m_SiegeTag.reset();
}

// Linux XP2 RVA 0x21e9630
void BarbarianAttackForce::SetSupportTag(const char* supportTag) {
    if (supportTag) m_SupportTag = supportTag;
    else m_SupportTag.reset();
}

// Linux XP2 RVA 0x2221bc0
BarbarianAttackForce::BarbarianAttackForce() = default;

// Linux XP2 RVA 0x22786f0
// Linux XP2 RVA 0x2278750
BarbarianAttackForce::~BarbarianAttackForce() = default;

// Linux XP2 RVA 0x231acc0
void BarbarianAttackForce::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231acf0
const char* BarbarianAttackForce::GetTypeName() const {
    return m_AttackForceType.c_str();
}

// Linux XP2 RVA 0x26b32a0
const char* BarbarianAttackForce::GetMeleeTag() const {
    return m_MeleeTag ? m_MeleeTag->c_str() : nullptr;
}

// Linux XP2 RVA 0x26b32d0
const char* BarbarianAttackForce::GetRangeTag() const {
    return m_RangeTag ? m_RangeTag->c_str() : nullptr;
}

// Linux XP2 RVA 0x26b3300
const char* BarbarianAttackForce::GetSiegeTag() const {
    return m_SiegeTag ? m_SiegeTag->c_str() : nullptr;
}

// Linux XP2 RVA 0x26b3330
const char* BarbarianAttackForce::GetSupportTag() const {
    return m_SupportTag ? m_SupportTag->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2283310
    [[nodiscard]] std::int32_t BarbarianAttackForce::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2221cc0
    void BarbarianAttackForce::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ab8c0
    void BarbarianAttackForce::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22abdf0
    [[nodiscard]] std::uint32_t BarbarianAttackForce::GetTypeHash() const { return m_AttackForceTypeHash; }

    // Linux XP2 RVA 0x28297d0
    [[nodiscard]] std::int32_t BarbarianAttackForce::GetNumMeleeUnits() const { return m_NumMeleeUnits; }

    // Linux XP2 RVA 0x2221cd0
    void BarbarianAttackForce::SetNumMeleeUnits(std::int32_t numMeleeUnits) { m_NumMeleeUnits = numMeleeUnits; }

    // Linux XP2 RVA 0x28297e0
    [[nodiscard]] std::int32_t BarbarianAttackForce::GetNumRangeUnits() const { return m_NumRangeUnits; }

    // Linux XP2 RVA 0x2221ce0
    void BarbarianAttackForce::SetNumRangeUnits(std::int32_t numRangeUnits) { m_NumRangeUnits = numRangeUnits; }

    // Linux XP2 RVA 0x28297f0
    [[nodiscard]] std::int32_t BarbarianAttackForce::GetNumSiegeUnits() const { return m_NumSiegeUnits; }

    // Linux XP2 RVA 0x2221cf0
    void BarbarianAttackForce::SetNumSiegeUnits(std::int32_t numSiegeUnits) { m_NumSiegeUnits = numSiegeUnits; }

    // Linux XP2 RVA 0x2829800
    [[nodiscard]] std::int32_t BarbarianAttackForce::GetNumSupportUnits() const { return m_NumSupportUnits; }

    // Linux XP2 RVA 0x2221d00
    void BarbarianAttackForce::SetNumSupportUnits(std::int32_t numSupportUnits) { m_NumSupportUnits = numSupportUnits; }

    // Linux XP2 RVA 0x2829980
    [[nodiscard]] bool BarbarianAttackForce::IsRaidingForce() const { return m_RaidingForce; }

    // Linux XP2 RVA 0x2221d10
    void BarbarianAttackForce::SetIsRaidingForce(bool raidingForce) { m_RaidingForce = raidingForce; }

    // Linux XP2 RVA 0x26b35e0
    [[nodiscard]] std::int32_t BarbarianAttackForce::GetSpawnRate() const { return m_SpawnRate; }

    // Linux XP2 RVA 0x2221d30
    void BarbarianAttackForce::SetSpawnRate(std::int32_t spawnRate) { m_SpawnRate = spawnRate; }

    // Linux XP2 RVA 0x28299a0
    [[nodiscard]] const Difficulty* BarbarianAttackForce::GetMaxDifficultyReference() const { return m_MaxDifficultyReference; }

    // Linux XP2 RVA 0x2283330
    void BarbarianAttackForce::SetMaxDifficultyReference(const Difficulty* maxDifficultyReference) { m_MaxDifficultyReference = maxDifficultyReference; }

    // Linux XP2 RVA 0x2829990
    [[nodiscard]] const Difficulty* BarbarianAttackForce::GetMinDifficultyReference() const { return m_MinDifficultyReference; }

    // Linux XP2 RVA 0x2283360
    void BarbarianAttackForce::SetMinDifficultyReference(const Difficulty* minDifficultyReference) { m_MinDifficultyReference = minDifficultyReference; }

}

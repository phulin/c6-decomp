#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2221cc0
void GameCore::Definition::BarbarianAttackForce::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2221cd0
void GameCore::Definition::BarbarianAttackForce::SetNumMeleeUnits(int32 numMeleeUnits) {
    this->m_NumMeleeUnits = numMeleeUnits;
}

// Linux XP2 RVA 0x2221ce0
void GameCore::Definition::BarbarianAttackForce::SetNumRangeUnits(int32 numRangeUnits) {
    this->m_NumRangeUnits = numRangeUnits;
}

// Linux XP2 RVA 0x2221cf0
void GameCore::Definition::BarbarianAttackForce::SetNumSiegeUnits(int32 numSiegeUnits) {
    this->m_NumSiegeUnits = numSiegeUnits;
}

// Linux XP2 RVA 0x2221d00
void GameCore::Definition::BarbarianAttackForce::SetNumSupportUnits(int32 numSupportUnits) {
    this->m_NumSupportUnits = numSupportUnits;
}

// Linux XP2 RVA 0x2221d10
void GameCore::Definition::BarbarianAttackForce::SetIsRaidingForce(bool raidingForce) {
    this->m_RaidingForce = raidingForce;
}

// Linux XP2 RVA 0x2221d30
void GameCore::Definition::BarbarianAttackForce::SetSpawnRate(int32 spawnRate) {
    this->m_SpawnRate = spawnRate;
}

// Linux XP2 RVA 0x2283310
int32 GameCore::Definition::BarbarianAttackForce::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ab8c0
void GameCore::Definition::BarbarianAttackForce::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22abdf0
uint32 GameCore::Definition::BarbarianAttackForce::GetTypeHash() const {
    return m_AttackForceTypeHash;
}

// Linux XP2 RVA 0x26b35e0
int32 GameCore::Definition::BarbarianAttackForce::GetSpawnRate() const {
    return m_SpawnRate;
}

// Linux XP2 RVA 0x28297d0
int32 GameCore::Definition::BarbarianAttackForce::GetNumMeleeUnits() const {
    return m_NumMeleeUnits;
}

// Linux XP2 RVA 0x28297e0
int32 GameCore::Definition::BarbarianAttackForce::GetNumRangeUnits() const {
    return m_NumRangeUnits;
}

// Linux XP2 RVA 0x28297f0
int32 GameCore::Definition::BarbarianAttackForce::GetNumSiegeUnits() const {
    return m_NumSiegeUnits;
}

// Linux XP2 RVA 0x2829800
int32 GameCore::Definition::BarbarianAttackForce::GetNumSupportUnits() const {
    return m_NumSupportUnits;
}

// Linux XP2 RVA 0x2829980
bool GameCore::Definition::BarbarianAttackForce::IsRaidingForce() const {
    return m_RaidingForce;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9410
void BarbarianAttackForce::SetAttackForceType(const char * attackForceType) {
    if (attackForceType) {
        m_AttackForceType = attackForceType;
        m_AttackForceTypeHash = GameCore::Utilities::MakeHash(attackForceType);
    } else {
        m_AttackForceType.Empty();
        m_AttackForceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e9450
void BarbarianAttackForce::SetMaxTargetDifficulty(const char * maxTargetDifficulty) {
    if (maxTargetDifficulty) m_MaxTargetDifficulty = maxTargetDifficulty;
    else m_MaxTargetDifficulty.Clear();
}

// Linux XP2 RVA 0x21e94b0
void BarbarianAttackForce::SetMeleeTag(const char * meleeTag) {
    if (meleeTag) m_MeleeTag = meleeTag;
    else m_MeleeTag.Clear();
}

// Linux XP2 RVA 0x21e9510
void BarbarianAttackForce::SetMinTargetDifficulty(const char * minTargetDifficulty) {
    if (minTargetDifficulty) m_MinTargetDifficulty = minTargetDifficulty;
    else m_MinTargetDifficulty.Clear();
}

// Linux XP2 RVA 0x21e9570
void BarbarianAttackForce::SetRangeTag(const char * rangeTag) {
    if (rangeTag) m_RangeTag = rangeTag;
    else m_RangeTag.Clear();
}

// Linux XP2 RVA 0x21e95d0
void BarbarianAttackForce::SetSiegeTag(const char * siegeTag) {
    if (siegeTag) m_SiegeTag = siegeTag;
    else m_SiegeTag.Clear();
}

// Linux XP2 RVA 0x21e9630
void BarbarianAttackForce::SetSupportTag(const char * supportTag) {
    if (supportTag) m_SupportTag = supportTag;
    else m_SupportTag.Clear();
}

// Linux XP2 RVA 0x2283330
void BarbarianAttackForce::SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference) { m_MaxDifficultyReference = maxDifficultyReference; }

// Linux XP2 RVA 0x2283360
void BarbarianAttackForce::SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference) { m_MinDifficultyReference = minDifficultyReference; }

// Linux XP2 RVA 0x231acc0
void BarbarianAttackForce::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231acf0
const char * BarbarianAttackForce::GetTypeName() const {
    return m_AttackForceType.c_str();
}

// Linux XP2 RVA 0x26b32a0
const char * BarbarianAttackForce::GetMeleeTag() const {
    return m_MeleeTag.IsValid() ? m_MeleeTag.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x26b32d0
const char * BarbarianAttackForce::GetRangeTag() const {
    return m_RangeTag.IsValid() ? m_RangeTag.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x26b3300
const char * BarbarianAttackForce::GetSiegeTag() const {
    return m_SiegeTag.IsValid() ? m_SiegeTag.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x26b3330
const char * BarbarianAttackForce::GetSupportTag() const {
    return m_SupportTag.IsValid() ? m_SupportTag.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2829990
const GameCore::Definition::Difficulty * BarbarianAttackForce::GetMinDifficultyReference() const { return m_MinDifficultyReference; }

// Linux XP2 RVA 0x28299a0
const GameCore::Definition::Difficulty * BarbarianAttackForce::GetMaxDifficultyReference() const { return m_MaxDifficultyReference; }

// Linux XP2 RVA 0x2221bc0
BarbarianAttackForce::BarbarianAttackForce() = default;

// Linux XP2 RVA 0x22786f0
// Linux XP2 RVA 0x2278750
BarbarianAttackForce::~BarbarianAttackForce() = default;

} // namespace GameCore::Definition

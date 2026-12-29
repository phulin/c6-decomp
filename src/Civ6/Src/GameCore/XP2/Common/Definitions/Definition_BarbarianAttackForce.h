#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Difficulty; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class BarbarianAttackForce final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AttackForceTypeHash;
    int32 m_NumMeleeUnits;
    int32 m_NumRangeUnits;
    int32 m_NumSiegeUnits;
    int32 m_NumSupportUnits;
    int32 m_SpawnRate;
    ::String::Basic m_AttackForceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MaxTargetDifficulty;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MeleeTag;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MinTargetDifficulty;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RangeTag;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_SiegeTag;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_SupportTag;
    bool m_RaidingForce : 1;
    const GameCore::Definition::Difficulty * m_MaxDifficultyReference;
    const GameCore::Definition::Difficulty * m_MinDifficultyReference;
public:
    // XP2 declaration 0x2221bc0
    BarbarianAttackForce() = default;
    // XP2 declaration 0x22786f0
    // XP2 declaration 0x2278750
    BarbarianAttackForce(const GameCore::Definition::BarbarianAttackForce &);
    BarbarianAttackForce(GameCore::Definition::BarbarianAttackForce &&);
    GameCore::Definition::BarbarianAttackForce & operator=(const GameCore::Definition::BarbarianAttackForce &);
    GameCore::Definition::BarbarianAttackForce & operator=(GameCore::Definition::BarbarianAttackForce &&);
    // XP2 declaration 0x2283310
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2221cc0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ab8c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22abdf0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231acf0
    const char * GetTypeName() const;
    const char * GetAttackForceType() const;
    uint32 GetAttackForceTypeHash() const;
    // XP2 declaration 0x21e9410
    void SetAttackForceType(const char * attackForceType);
    const char * GetMaxTargetDifficulty() const;
    // XP2 declaration 0x21e9450
    void SetMaxTargetDifficulty(const char * maxTargetDifficulty);
    // XP2 declaration 0x26b32a0
    const char * GetMeleeTag() const;
    // XP2 declaration 0x21e94b0
    void SetMeleeTag(const char * meleeTag);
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
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianAttackForce; }

namespace GameCore::Definition {

class BarbarianAttackForceCollectionBuilder {
public:
    // XP2 declaration 0x21e96a0
    static GameCore::Definition::BarbarianAttackForce * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9950
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9960
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::BarbarianAttackForce::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianAttackForce::SetNumMeleeUnits(int32 numMeleeUnits) {
    this->m_NumMeleeUnits = numMeleeUnits;
}
inline void GameCore::Definition::BarbarianAttackForce::SetNumRangeUnits(int32 numRangeUnits) {
    this->m_NumRangeUnits = numRangeUnits;
}
inline void GameCore::Definition::BarbarianAttackForce::SetNumSiegeUnits(int32 numSiegeUnits) {
    this->m_NumSiegeUnits = numSiegeUnits;
}
inline void GameCore::Definition::BarbarianAttackForce::SetNumSupportUnits(int32 numSupportUnits) {
    this->m_NumSupportUnits = numSupportUnits;
}
inline void GameCore::Definition::BarbarianAttackForce::SetIsRaidingForce(bool raidingForce) {
    this->m_RaidingForce = raidingForce;
}
inline void GameCore::Definition::BarbarianAttackForce::SetSpawnRate(int32 spawnRate) {
    this->m_SpawnRate = spawnRate;
}
inline int32 GameCore::Definition::BarbarianAttackForce::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BarbarianAttackForce::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianAttackForce::GetTypeHash() const {
    return m_AttackForceTypeHash;
}
inline int32 GameCore::Definition::BarbarianAttackForce::GetSpawnRate() const {
    return m_SpawnRate;
}
inline int32 GameCore::Definition::BarbarianAttackForce::GetNumMeleeUnits() const {
    return m_NumMeleeUnits;
}
inline int32 GameCore::Definition::BarbarianAttackForce::GetNumRangeUnits() const {
    return m_NumRangeUnits;
}
inline int32 GameCore::Definition::BarbarianAttackForce::GetNumSiegeUnits() const {
    return m_NumSiegeUnits;
}
inline int32 GameCore::Definition::BarbarianAttackForce::GetNumSupportUnits() const {
    return m_NumSupportUnits;
}
inline bool GameCore::Definition::BarbarianAttackForce::IsRaidingForce() const {
    return m_RaidingForce;
}

namespace GameCore::Definition {
inline void BarbarianAttackForce::SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference) { m_MaxDifficultyReference = maxDifficultyReference; }
}
namespace GameCore::Definition {
inline void BarbarianAttackForce::SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference) { m_MinDifficultyReference = minDifficultyReference; }
}
namespace GameCore::Definition {
inline void BarbarianAttackForce::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * BarbarianAttackForce::GetMeleeTag() const {
    return m_MeleeTag.IsValid() ? m_MeleeTag.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * BarbarianAttackForce::GetRangeTag() const {
    return m_RangeTag.IsValid() ? m_RangeTag.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * BarbarianAttackForce::GetSiegeTag() const {
    return m_SiegeTag.IsValid() ? m_SiegeTag.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * BarbarianAttackForce::GetSupportTag() const {
    return m_SupportTag.IsValid() ? m_SupportTag.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Difficulty * BarbarianAttackForce::GetMinDifficultyReference() const { return m_MinDifficultyReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Difficulty * BarbarianAttackForce::GetMaxDifficultyReference() const { return m_MaxDifficultyReference; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231acf0
inline const char * BarbarianAttackForce::GetTypeName() const {
    return m_AttackForceType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21e9970
void ResolveReferences_BarbarianAttackForceMaxDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianAttackForceCollection & barbarianAttackForce, const GameCore::Definition::DifficultyCollection & difficultyDefinitions);
// XP2 declaration 0x21e9980
void ResolveReferences_BarbarianAttackForceMinDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianAttackForceCollection & barbarianAttackForce, const GameCore::Definition::DifficultyCollection & difficultyDefinitions);

} // namespace GameCore::Definition

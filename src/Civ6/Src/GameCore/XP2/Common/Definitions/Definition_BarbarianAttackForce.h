#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Difficulty; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

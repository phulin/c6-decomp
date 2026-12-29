#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void BarbarianAttackForce::SetAttackForceType(const char * attackForceType) {
    if (attackForceType) {
        m_AttackForceType = attackForceType;
        m_AttackForceTypeHash = GameCore::Utilities::MakeHash(attackForceType);
    } else {
        m_AttackForceType.Empty();
        m_AttackForceTypeHash = 0;
    }
}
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
}

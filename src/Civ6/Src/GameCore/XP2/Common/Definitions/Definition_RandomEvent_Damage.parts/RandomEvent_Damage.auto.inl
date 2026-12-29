#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_Damage.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomEvent_Damage::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_Damage::SetExtraRangePercentage(int32 extraRangePercentage) {
    this->m_ExtraRangePercentage = extraRangePercentage;
}
inline void GameCore::Definition::RandomEvent_Damage::SetFalloutDuration(int32 falloutDuration) {
    this->m_FalloutDuration = falloutDuration;
}
inline void GameCore::Definition::RandomEvent_Damage::SetMaxHP(int32 maxHP) {
    this->m_MaxHP = maxHP;
}
inline void GameCore::Definition::RandomEvent_Damage::SetMinHP(int32 minHP) {
    this->m_MinHP = minHP;
}
inline void GameCore::Definition::RandomEvent_Damage::SetPercentage(int32 percentage) {
    this->m_Percentage = percentage;
}
inline int32 GameCore::Definition::RandomEvent_Damage::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomEvent_Damage::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_Damage::GetDamageTypeHash() const {
    return m_DamageTypeHash;
}
inline uint32 GameCore::Definition::RandomEvent_Damage::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
inline int32 GameCore::Definition::RandomEvent_Damage::GetMinHP() const {
    return m_MinHP;
}
inline int32 GameCore::Definition::RandomEvent_Damage::GetMaxHP() const {
    return m_MaxHP;
}
inline int32 GameCore::Definition::RandomEvent_Damage::GetFalloutDuration() const {
    return m_FalloutDuration;
}
namespace GameCore::Definition {
inline void RandomEvent_Damage::SetDamageType(const char * damageType) {
    if (damageType) {
        m_DamageType = damageType;
        m_DamageTypeHash = GameCore::Utilities::MakeHash(damageType);
    } else {
        m_DamageType.Empty();
        m_DamageTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Damage::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Damage::SetRandomEventReference(const GameCore::Definition::RandomEvent * randomEventReference) { m_RandomEventReference = randomEventReference; }
}
namespace GameCore::Definition {
inline void RandomEvent_Damage::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::RandomEvent * RandomEvent_Damage::GetRandomEventReference() const { return m_RandomEventReference; }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void RandomEvent_Damage::SetCoastalLowlandPercentage(const GameCore::Optional<int> & coastalLowlandPercentage) {
    m_CoastalLowlandPercentage = coastalLowlandPercentage;
}
}
namespace GameCore::Definition {
inline void RandomEvent_Damage::SetMaxTurn(const GameCore::Optional<int> & maxTurn) {
    m_MaxTurn = maxTurn;
}
}
namespace GameCore::Definition {
inline void RandomEvent_Damage::SetMinTurn(const GameCore::Optional<int> & minTurn) {
    m_MinTurn = minTurn;
}
}

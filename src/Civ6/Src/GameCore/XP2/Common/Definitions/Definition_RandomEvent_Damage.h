#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class RandomEvent_Damage final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DamageTypeHash;
    uint32 m_RandomEventTypeHash;
    int32 m_ExtraRangePercentage;
    int32 m_FalloutDuration;
    int32 m_MaxHP;
    int32 m_MinHP;
    int32 m_Percentage;
    GameCore::Optional<int> m_CoastalLowlandPercentage;
    GameCore::Optional<int> m_MaxTurn;
    GameCore::Optional<int> m_MinTurn;
    ::String::Basic m_DamageType;
    ::String::Basic m_RandomEventType;
    const GameCore::Definition::RandomEvent * m_RandomEventReference;
public:
    // XP2 declaration 0x2245b00
    RandomEvent_Damage() = default;
    // XP2 declaration 0x227f590
    // XP2 declaration 0x227f5c0
    RandomEvent_Damage(const GameCore::Definition::RandomEvent_Damage &);
    RandomEvent_Damage(GameCore::Definition::RandomEvent_Damage &&);
    GameCore::Definition::RandomEvent_Damage & operator=(const GameCore::Definition::RandomEvent_Damage &);
    GameCore::Definition::RandomEvent_Damage & operator=(GameCore::Definition::RandomEvent_Damage &&);
    // XP2 declaration 0x229c890
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2245b80
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2974aa0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9040
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2974a80
    GameCore::Optional<int> GetCoastalLowlandPercentage() const;
    // XP2 declaration 0x2245b90
    void SetCoastalLowlandPercentage(const GameCore::Optional<int> & coastalLowlandPercentage);
    const char * GetDamageType() const;
    // XP2 declaration 0x2a133e0
    uint32 GetDamageTypeHash() const;
    // XP2 declaration 0x2208ca0
    void SetDamageType(const char * damageType);
    // XP2 declaration 0x2dd94d0
    int32 GetExtraRangePercentage() const;
    // XP2 declaration 0x2245ba0
    void SetExtraRangePercentage(int32 extraRangePercentage);
    // XP2 declaration 0x2a134a0
    int32 GetFalloutDuration() const;
    // XP2 declaration 0x2245bb0
    void SetFalloutDuration(int32 falloutDuration);
    // XP2 declaration 0x2a13430
    int32 GetMaxHP() const;
    // XP2 declaration 0x2245bc0
    void SetMaxHP(int32 maxHP);
    // XP2 declaration 0x2974a50
    GameCore::Optional<int> GetMaxTurn() const;
    // XP2 declaration 0x2245bd0
    void SetMaxTurn(const GameCore::Optional<int> & maxTurn);
    // XP2 declaration 0x2a13420
    int32 GetMinHP() const;
    // XP2 declaration 0x2245be0
    void SetMinHP(int32 minHP);
    // XP2 declaration 0x2974a30
    GameCore::Optional<int> GetMinTurn() const;
    // XP2 declaration 0x2245bf0
    void SetMinTurn(const GameCore::Optional<int> & minTurn);
    // XP2 declaration 0x2974a70
    int32 GetPercentage() const;
    // XP2 declaration 0x2245c00
    void SetPercentage(int32 percentage);
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2a13410
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2208ce0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2a13490
    const GameCore::Definition::RandomEvent * GetRandomEventReference() const;
    // XP2 declaration 0x229da30
    void SetRandomEventReference(const GameCore::Definition::RandomEvent * randomEventReference);
    // XP2 declaration 0x231da20
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_Damage; }

namespace GameCore::Definition {

class RandomEvent_DamageCollectionBuilder {
public:
    // XP2 declaration 0x2208d20
    static GameCore::Definition::RandomEvent_Damage * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2208f90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x2974a70
inline int32 GameCore::Definition::RandomEvent_Damage::GetPercentage() const {
    return m_Percentage;
}

// Linux XP2 RVA 0x2dd94d0
inline int32 GameCore::Definition::RandomEvent_Damage::GetExtraRangePercentage() const {
    return m_ExtraRangePercentage;
}

// Linux XP2 RVA 0x2974a30
inline GameCore::Optional<int> GameCore::Definition::RandomEvent_Damage::GetMinTurn() const {
    return m_MinTurn;
}

// Linux XP2 RVA 0x2974a50
inline GameCore::Optional<int> GameCore::Definition::RandomEvent_Damage::GetMaxTurn() const {
    return m_MaxTurn;
}

// Linux XP2 RVA 0x2974a80
inline GameCore::Optional<int> GameCore::Definition::RandomEvent_Damage::GetCoastalLowlandPercentage() const {
    return m_CoastalLowlandPercentage;
}

// Linux XP2 RVA 0x2974aa0
inline uint32 GameCore::Definition::RandomEvent_Damage::GetCollectionIndex() const {
    return m_CollectionIndex;
}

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
inline void RandomEvent_Damage::SetRandomEventReference(const GameCore::Definition::RandomEvent * randomEventReference) { m_RandomEventReference = randomEventReference; }
}
namespace GameCore::Definition {
inline void RandomEvent_Damage::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::RandomEvent * RandomEvent_Damage::GetRandomEventReference() const { return m_RandomEventReference; }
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

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2208fa0
void ResolveReferences_RandomEvent_DamageRandomEventReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEvent_DamageCollection & randomEvent_Damage, const GameCore::Definition::RandomEventCollection & randomEventDefinitions);

} // namespace GameCore::Definition

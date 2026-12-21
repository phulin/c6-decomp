#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2245b80
void GameCore::Definition::RandomEvent_Damage::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2245ba0
void GameCore::Definition::RandomEvent_Damage::SetExtraRangePercentage(int32 extraRangePercentage) {
    this->m_ExtraRangePercentage = extraRangePercentage;
}

// Linux XP2 RVA 0x2245bb0
void GameCore::Definition::RandomEvent_Damage::SetFalloutDuration(int32 falloutDuration) {
    this->m_FalloutDuration = falloutDuration;
}

// Linux XP2 RVA 0x2245bc0
void GameCore::Definition::RandomEvent_Damage::SetMaxHP(int32 maxHP) {
    this->m_MaxHP = maxHP;
}

// Linux XP2 RVA 0x2245be0
void GameCore::Definition::RandomEvent_Damage::SetMinHP(int32 minHP) {
    this->m_MinHP = minHP;
}

// Linux XP2 RVA 0x2245c00
void GameCore::Definition::RandomEvent_Damage::SetPercentage(int32 percentage) {
    this->m_Percentage = percentage;
}

// Linux XP2 RVA 0x229c890
int32 GameCore::Definition::RandomEvent_Damage::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f9040
void GameCore::Definition::RandomEvent_Damage::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2974a70
int32 GameCore::Definition::RandomEvent_Damage::GetPercentage() const {
    return m_Percentage;
}

// Linux XP2 RVA 0x2974aa0
uint32 GameCore::Definition::RandomEvent_Damage::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2a133e0
uint32 GameCore::Definition::RandomEvent_Damage::GetDamageTypeHash() const {
    return m_DamageTypeHash;
}

// Linux XP2 RVA 0x2a13410
uint32 GameCore::Definition::RandomEvent_Damage::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

// Linux XP2 RVA 0x2a13420
int32 GameCore::Definition::RandomEvent_Damage::GetMinHP() const {
    return m_MinHP;
}

// Linux XP2 RVA 0x2a13430
int32 GameCore::Definition::RandomEvent_Damage::GetMaxHP() const {
    return m_MaxHP;
}

// Linux XP2 RVA 0x2a134a0
int32 GameCore::Definition::RandomEvent_Damage::GetFalloutDuration() const {
    return m_FalloutDuration;
}

// Linux XP2 RVA 0x2dd94d0
int32 GameCore::Definition::RandomEvent_Damage::GetExtraRangePercentage() const {
    return m_ExtraRangePercentage;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208ca0
void RandomEvent_Damage::SetDamageType(const char * damageType) {
    if (damageType) {
        m_DamageType = damageType;
        m_DamageTypeHash = GameCore::Utilities::MakeHash(damageType);
    } else {
        m_DamageType.Empty();
        m_DamageTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2208ce0
void RandomEvent_Damage::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x229da30
void RandomEvent_Damage::SetRandomEventReference(const GameCore::Definition::RandomEvent * randomEventReference) { m_RandomEventReference = randomEventReference; }

// Linux XP2 RVA 0x231da20
void RandomEvent_Damage::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2a13490
const GameCore::Definition::RandomEvent * RandomEvent_Damage::GetRandomEventReference() const { return m_RandomEventReference; }

// Linux XP2 RVA 0x2245b00
RandomEvent_Damage::RandomEvent_Damage() = default;

// Linux XP2 RVA 0x227f590
// Linux XP2 RVA 0x227f5c0
RandomEvent_Damage::~RandomEvent_Damage() = default;

// Linux XP2 RVA 0x2974a80
GameCore::Optional<int> RandomEvent_Damage::GetCoastalLowlandPercentage() const {
    return m_CoastalLowlandPercentage;
}

// Linux XP2 RVA 0x2245b90
void RandomEvent_Damage::SetCoastalLowlandPercentage(const GameCore::Optional<int> & coastalLowlandPercentage) {
    m_CoastalLowlandPercentage = coastalLowlandPercentage;
}

// Linux XP2 RVA 0x2974a50
GameCore::Optional<int> RandomEvent_Damage::GetMaxTurn() const {
    return m_MaxTurn;
}

// Linux XP2 RVA 0x2245bd0
void RandomEvent_Damage::SetMaxTurn(const GameCore::Optional<int> & maxTurn) {
    m_MaxTurn = maxTurn;
}

// Linux XP2 RVA 0x2974a30
GameCore::Optional<int> RandomEvent_Damage::GetMinTurn() const {
    return m_MinTurn;
}

// Linux XP2 RVA 0x2245bf0
void RandomEvent_Damage::SetMinTurn(const GameCore::Optional<int> & minTurn) {
    m_MinTurn = minTurn;
}

} // namespace GameCore::Definition

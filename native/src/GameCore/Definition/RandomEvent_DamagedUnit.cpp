#include "String/BasicT.inl"
#include "GameCore/Definition/RandomEvent_DamagedUnit.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2245d70
void GameCore::Definition::RandomEvent_DamagedUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22f9340
void GameCore::Definition::RandomEvent_DamagedUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a13950
uint32 GameCore::Definition::RandomEvent_DamagedUnit::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x2a13960
uint32 GameCore::Definition::RandomEvent_DamagedUnit::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208fb0
void RandomEvent_DamagedUnit::SetRandomEventType(const char * randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2208ff0
void RandomEvent_DamagedUnit::SetUnitType(const char * unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x231da50
void RandomEvent_DamagedUnit::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2245d10
RandomEvent_DamagedUnit::RandomEvent_DamagedUnit() = default;

// Linux XP2 RVA 0x227f5e0
// Linux XP2 RVA 0x227f610
RandomEvent_DamagedUnit::~RandomEvent_DamagedUnit() = default;

} // namespace GameCore::Definition

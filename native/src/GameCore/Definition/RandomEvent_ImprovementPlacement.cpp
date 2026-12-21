#include "String/BasicT.inl"
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2245ed0
void GameCore::Definition::RandomEvent_ImprovementPlacement::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22f9c40
void GameCore::Definition::RandomEvent_ImprovementPlacement::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2974e40
uint32 GameCore::Definition::RandomEvent_ImprovementPlacement::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

// Linux XP2 RVA 0x2974e50
uint32 GameCore::Definition::RandomEvent_ImprovementPlacement::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209390
void RandomEvent_ImprovementPlacement::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22093d0
void RandomEvent_ImprovementPlacement::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231dae0
void RandomEvent_ImprovementPlacement::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2245e70
RandomEvent_ImprovementPlacement::RandomEvent_ImprovementPlacement() = default;

// Linux XP2 RVA 0x227f6d0
// Linux XP2 RVA 0x227f700
RandomEvent_ImprovementPlacement::~RandomEvent_ImprovementPlacement() = default;

} // namespace GameCore::Definition

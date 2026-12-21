#include "String/BasicT.inl"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2246110
void GameCore::Definition::RandomEvent_PillagedImprovement::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229cfc0
int32 GameCore::Definition::RandomEvent_PillagedImprovement::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22fa840
void GameCore::Definition::RandomEvent_PillagedImprovement::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209a40
void RandomEvent_PillagedImprovement::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2209a60
void RandomEvent_PillagedImprovement::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
    } else {
        m_RandomEventType.Empty();
    }
}

// Linux XP2 RVA 0x231dba0
void RandomEvent_PillagedImprovement::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x29740b0
const char * RandomEvent_PillagedImprovement::GetImprovementType() const { return m_ImprovementType.c_str(); }

// Linux XP2 RVA 0x22460b0
RandomEvent_PillagedImprovement::RandomEvent_PillagedImprovement() = default;

// Linux XP2 RVA 0x227f820
// Linux XP2 RVA 0x227f850
RandomEvent_PillagedImprovement::~RandomEvent_PillagedImprovement() = default;

} // namespace GameCore::Definition

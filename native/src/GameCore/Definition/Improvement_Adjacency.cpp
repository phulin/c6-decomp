#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"

// Linux XP2 RVA 0x223b810
void GameCore::Definition::Improvement_Adjacency::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2296d30
int32 GameCore::Definition::Improvement_Adjacency::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22de090
void GameCore::Definition::Improvement_Adjacency::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5df0
const GameCore::Definition::Adjacency_YieldChange * Improvement_Adjacency::GetYieldChangeReference() const { return m_YieldChangeReference; }

// Linux XP2 RVA 0x21ffc60
void Improvement_Adjacency::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x21ffc80
void Improvement_Adjacency::SetYieldChangeId(const char * yieldChangeId) {
    if (yieldChangeId) {
        m_YieldChangeId = yieldChangeId;
    } else {
        m_YieldChangeId.Empty();
    }
}

// Linux XP2 RVA 0x2298a20
void Improvement_Adjacency::SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference) { m_YieldChangeReference = yieldChangeReference; }

// Linux XP2 RVA 0x231ca60
void Improvement_Adjacency::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2a41300
const char * Improvement_Adjacency::GetYieldChangeId() const { return m_YieldChangeId.c_str(); }

// Linux XP2 RVA 0x223b7b0
Improvement_Adjacency::Improvement_Adjacency() = default;

// Linux XP2 RVA 0x227d620
// Linux XP2 RVA 0x227d650
Improvement_Adjacency::~Improvement_Adjacency() = default;

} // namespace GameCore::Definition

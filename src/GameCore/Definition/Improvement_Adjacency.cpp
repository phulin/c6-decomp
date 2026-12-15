#include "GameCore/Definition/Improvement_Adjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ffc60
void Improvement_Adjacency::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x21ffc80
void Improvement_Adjacency::SetYieldChangeId(const char* yieldChangeId) {
    m_YieldChangeId = yieldChangeId ? yieldChangeId : "";
}

// Linux XP2 RVA 0x223b7b0
Improvement_Adjacency::Improvement_Adjacency() = default;

// Linux XP2 RVA 0x227d620
// Linux XP2 RVA 0x227d650
Improvement_Adjacency::~Improvement_Adjacency() = default;

// Linux XP2 RVA 0x231ca60
void Improvement_Adjacency::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2296d30
    [[nodiscard]] std::int32_t Improvement_Adjacency::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223b810
    void Improvement_Adjacency::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22de090
    void Improvement_Adjacency::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2298a20
    void Improvement_Adjacency::SetYieldChangeReference(const Adjacency_YieldChange* yieldChangeReference) { m_YieldChangeReference = yieldChangeReference; }

    // Linux XP2 RVA 0x2a41300
    [[nodiscard]] const char* Improvement_Adjacency::GetYieldChangeId() const { return m_YieldChangeId.c_str(); }

    // Linux XP2 RVA 0x21d5df0
    [[nodiscard]] const Adjacency_YieldChange* Improvement_Adjacency::GetYieldChangeReference() const { return m_YieldChangeReference; }

}

#include "GameCore/Definition/Improvement_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201050
void Improvement_YieldChange::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2201070
void Improvement_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x223d630
Improvement_YieldChange::Improvement_YieldChange() = default;

// Linux XP2 RVA 0x227da20
// Linux XP2 RVA 0x227da50
Improvement_YieldChange::~Improvement_YieldChange() = default;

// Linux XP2 RVA 0x231cbf0
void Improvement_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22986d0
    [[nodiscard]] std::int32_t Improvement_YieldChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223d690
    void Improvement_YieldChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e1420
    void Improvement_YieldChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223d6a0
    void Improvement_YieldChange::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x2299000
    void Improvement_YieldChange::SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }

    // Linux XP2 RVA 0x2299030
    void Improvement_YieldChange::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x21d5db0
    [[nodiscard]] const Yield* Improvement_YieldChange::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x21d5da0
    [[nodiscard]] std::int32_t Improvement_YieldChange::GetYieldChange() const { return m_YieldChange; }

}

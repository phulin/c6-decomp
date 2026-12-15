#include "GameCore/Definition/GreatWork_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe280
void GreatWork_YieldChange::SetGreatWorkType(const char* greatWorkType) {
    m_GreatWorkType = greatWorkType ? greatWorkType : "";
}

// Linux XP2 RVA 0x21fe2a0
void GreatWork_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2239640
GreatWork_YieldChange::GreatWork_YieldChange() = default;

// Linux XP2 RVA 0x227d090
// Linux XP2 RVA 0x227d0c0
GreatWork_YieldChange::~GreatWork_YieldChange() = default;

// Linux XP2 RVA 0x231c850
void GreatWork_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22965a0
    [[nodiscard]] std::int32_t GreatWork_YieldChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22396a0
    void GreatWork_YieldChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22da3b0
    void GreatWork_YieldChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22396b0
    void GreatWork_YieldChange::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x2296a30
    void GreatWork_YieldChange::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x2059300
    [[nodiscard]] const Yield* GreatWork_YieldChange::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x20592f0
    [[nodiscard]] std::int32_t GreatWork_YieldChange::GetYieldChange() const { return m_YieldChange; }

}

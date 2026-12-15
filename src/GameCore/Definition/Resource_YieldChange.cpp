#include "GameCore/Definition/Resource_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216720
void Resource_YieldChange::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x2216740
void Resource_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x226cf90
Resource_YieldChange::Resource_YieldChange() = default;

// Linux XP2 RVA 0x227ff80
// Linux XP2 RVA 0x227ffb0
Resource_YieldChange::~Resource_YieldChange() = default;

// Linux XP2 RVA 0x231dfb0
void Resource_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2320190
    [[nodiscard]] std::int32_t Resource_YieldChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226cff0
    void Resource_YieldChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ff6f0
    void Resource_YieldChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226d000
    void Resource_YieldChange::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x23205d0
    void Resource_YieldChange::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x21d6860
    [[nodiscard]] const Yield* Resource_YieldChange::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x21d6850
    [[nodiscard]] std::int32_t Resource_YieldChange::GetYieldChange() const { return m_YieldChange; }

}

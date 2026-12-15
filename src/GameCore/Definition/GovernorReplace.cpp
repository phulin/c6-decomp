#include "GameCore/Definition/GovernorReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbfe0
void GovernorReplace::SetReplacesGovernorType(const char* replacesGovernorType) {
    m_ReplacesGovernorType = replacesGovernorType ? replacesGovernorType : "";
}

// Linux XP2 RVA 0x21fc000
void GovernorReplace::SetUniqueGovernorType(const char* uniqueGovernorType) {
    m_UniqueGovernorType = uniqueGovernorType ? uniqueGovernorType : "";
}

// Linux XP2 RVA 0x22373d0
GovernorReplace::GovernorReplace() = default;

// Linux XP2 RVA 0x227cae0
// Linux XP2 RVA 0x227cb10
GovernorReplace::~GovernorReplace() = default;

// Linux XP2 RVA 0x231c6c0
void GovernorReplace::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2295ae0
    [[nodiscard]] std::int32_t GovernorReplace::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2237430
    void GovernorReplace::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d74f0
    void GovernorReplace::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2295b00
    void GovernorReplace::SetBaseGovernorReference(const Governor* baseGovernorReference) { m_BaseGovernorReference = baseGovernorReference; }

    // Linux XP2 RVA 0x2295b30
    void GovernorReplace::SetReplacementGovernorReference(const Governor* replacementGovernorReference) { m_ReplacementGovernorReference = replacementGovernorReference; }

    // Linux XP2 RVA 0x2b0d5b0
    [[nodiscard]] const Governor* GovernorReplace::GetBaseGovernorReference() const { return m_BaseGovernorReference; }

    // Linux XP2 RVA 0x2b0d5c0
    [[nodiscard]] std::uint32_t GovernorReplace::GetCollectionIndex() const { return m_CollectionIndex; }

}

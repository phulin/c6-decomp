#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22059f0
void Policy_XP1::SetMaximumGameEra(const char* maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.reset();
}

// Linux XP2 RVA 0x2205a50
void Policy_XP1::SetMinimumGameEra(const char* minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.reset();
}

// Linux XP2 RVA 0x2205ab0
void Policy_XP1::SetPolicyType(const char* policyType) {
    m_PolicyType = policyType ? policyType : "";
    m_PolicyTypeHash = policyType ? GameCore::Utilities::MakeHash(policyType) : 0;
}

// Linux XP2 RVA 0x2241c90
Policy_XP1::Policy_XP1() = default;

// Linux XP2 RVA 0x227e9e0
// Linux XP2 RVA 0x227ea20
Policy_XP1::~Policy_XP1() = default;

// Linux XP2 RVA 0x231d4c0
void Policy_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d4f0
const char* Policy_XP1::GetTypeName() const {
    return m_PolicyType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229ab80
    [[nodiscard]] std::int32_t Policy_XP1::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2241d10
    void Policy_XP1::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f0330
    void Policy_XP1::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2241d20
    void Policy_XP1::SetIsRequiresDarkAge(bool requiresDarkAge) { m_RequiresDarkAge = requiresDarkAge; }

    // Linux XP2 RVA 0x2241d30
    void Policy_XP1::SetIsRequiresGoldenAge(bool requiresGoldenAge) { m_RequiresGoldenAge = requiresGoldenAge; }

    // Linux XP2 RVA 0x229aba0
    void Policy_XP1::SetMaximumGameEraReference(const Era* maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }

    // Linux XP2 RVA 0x229abd0
    void Policy_XP1::SetMinimumGameEraReference(const Era* minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }

    // Linux XP2 RVA 0x2a80eb0
    [[nodiscard]] const char* Policy_XP1::GetMaximumGameEra() const { return m_MaximumGameEra ? m_MaximumGameEra->c_str() : nullptr; }

    // Linux XP2 RVA 0x20368e0
    [[nodiscard]] const Era* Policy_XP1::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }

    // Linux XP2 RVA 0x2a80e80
    [[nodiscard]] const char* Policy_XP1::GetMinimumGameEra() const { return m_MinimumGameEra ? m_MinimumGameEra->c_str() : nullptr; }

    // Linux XP2 RVA 0x20368c0
    [[nodiscard]] const Era* Policy_XP1::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }

    // Linux XP2 RVA 0x20368a0
    [[nodiscard]] bool Policy_XP1::IsRequiresDarkAge() const { return m_RequiresDarkAge; }

    // Linux XP2 RVA 0x20368b0
    [[nodiscard]] bool Policy_XP1::IsRequiresGoldenAge() const { return m_RequiresGoldenAge; }

    // Linux XP2 RVA 0x203ec10
    [[nodiscard]] std::uint32_t Policy_XP1::GetTypeHash() const { return m_PolicyTypeHash; }

}

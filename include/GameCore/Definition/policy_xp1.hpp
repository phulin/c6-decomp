#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Policy_XP1 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x229ab80
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2241d10
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f0330
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2241d20
    void SetIsRequiresDarkAge(bool requiresDarkAge) { m_RequiresDarkAge = requiresDarkAge; }
    // Linux XP2 RVA 0x2241d30
    void SetIsRequiresGoldenAge(bool requiresGoldenAge) { m_RequiresGoldenAge = requiresGoldenAge; }
    // Linux XP2 RVA 0x229aba0
    void SetMaximumGameEraReference(const Era* maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }
    // Linux XP2 RVA 0x229abd0
    void SetMinimumGameEraReference(const Era* minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }

    std::optional<std::string> m_MaximumGameEra{};
    std::optional<std::string> m_MinimumGameEra{};
    bool m_RequiresDarkAge{};
    bool m_RequiresGoldenAge{};
    const Era* m_MaximumGameEraReference{};
    const Era* m_MinimumGameEraReference{};

    // Linux XP2 RVA 0x2a80eb0
    [[nodiscard]] const char* GetMaximumGameEra() const { return m_MaximumGameEra ? m_MaximumGameEra->c_str() : nullptr; }
    // Linux XP2 RVA 0x20368e0
    [[nodiscard]] const Era* GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
    // Linux XP2 RVA 0x2a80e80
    [[nodiscard]] const char* GetMinimumGameEra() const { return m_MinimumGameEra ? m_MinimumGameEra->c_str() : nullptr; }
    // Linux XP2 RVA 0x20368c0
    [[nodiscard]] const Era* GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }
    // Linux XP2 RVA 0x20368a0
    [[nodiscard]] bool IsRequiresDarkAge() const { return m_RequiresDarkAge; }
    // Linux XP2 RVA 0x20368b0
    [[nodiscard]] bool IsRequiresGoldenAge() const { return m_RequiresGoldenAge; }

    std::uint32_t m_PolicyTypeHash{};

    // Linux XP2 RVA 0x203ec10
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PolicyTypeHash; }

    // XP2 declaration 0x22059f0
    void SetMaximumGameEra(const char * maximumGameEra);
    // XP2 declaration 0x2205a50
    void SetMinimumGameEra(const char * minimumGameEra);
    // XP2 declaration 0x2205ab0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2241c90
    static void Construct();
    // XP2 declaration 0x227e9e0
    // XP2 declaration 0x227ea20
    void Destruct();
    // XP2 declaration 0x231d4c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d4f0
    const char * GetTypeName() const;
};
}

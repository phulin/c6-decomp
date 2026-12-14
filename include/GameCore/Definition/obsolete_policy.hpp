#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ObsoletePolicy : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x229a690
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2241290
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22eece0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229a6b0
    void SetObsoletePolicyReference(const Policy* obsoletePolicyReference) { m_ObsoletePolicyReference = obsoletePolicyReference; }
    // Linux XP2 RVA 0x229a6e0
    void SetPolicyReference(const Policy* policyReference) { m_PolicyReference = policyReference; }
    // Linux XP2 RVA 0x229a710
    void SetRequiresAvailableGreatPersonClassReference(const GreatPersonClass* requiresAvailableGreatPersonClassReference) { m_RequiresAvailableGreatPersonClassReference = requiresAvailableGreatPersonClassReference; }

    std::optional<std::string> m_ObsoletePolicy{};
    std::optional<std::string> m_RequiresAvailableGreatPersonClass{};
    const Policy* m_ObsoletePolicyReference{};
    const Policy* m_PolicyReference{};
    const GreatPersonClass* m_RequiresAvailableGreatPersonClassReference{};

    // Linux XP2 RVA 0x2a80fd0
    [[nodiscard]] const char* GetObsoletePolicy() const { return m_ObsoletePolicy ? m_ObsoletePolicy->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a81000
    [[nodiscard]] const Policy* GetObsoletePolicyReference() const { return m_ObsoletePolicyReference; }
    // Linux XP2 RVA 0x2a80fc0
    [[nodiscard]] const Policy* GetPolicyReference() const { return m_PolicyReference; }
    // Linux XP2 RVA 0x2a81010
    [[nodiscard]] const char* GetRequiresAvailableGreatPersonClass() const { return m_RequiresAvailableGreatPersonClass ? m_RequiresAvailableGreatPersonClass->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a81040
    [[nodiscard]] const GreatPersonClass* GetRequiresAvailableGreatPersonClassReference() const { return m_RequiresAvailableGreatPersonClassReference; }

    // XP2 declaration 0x2204e80
    void SetObsoletePolicy(const char * obsoletePolicy);
    // XP2 declaration 0x2204ee0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2204f00
    void SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass);
    // XP2 declaration 0x2241210
    static void Construct();
    // XP2 declaration 0x227e7c0
    // XP2 declaration 0x227e800
    void Destruct();
    // XP2 declaration 0x231d3e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

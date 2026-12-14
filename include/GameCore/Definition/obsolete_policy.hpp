#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ObsoletePolicy : public IProperties {
public:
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

public:
    // XP2 declaration 0x2204e80
    void SetObsoletePolicy(const char * obsoletePolicy);
    // XP2 declaration 0x2204ee0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2204f00
    void SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass);
    // XP2 declaration 0x2241210
    static void Construct();
    // XP2 declaration 0x2241290
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e7c0
    // XP2 declaration 0x227e800
    void Destruct();
    // XP2 declaration 0x229a690
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a6b0
    void SetObsoletePolicyReference(const GameCore::Definition::Policy * obsoletePolicyReference);
    // XP2 declaration 0x229a6e0
    void SetPolicyReference(const GameCore::Definition::Policy * policyReference);
    // XP2 declaration 0x229a710
    void SetRequiresAvailableGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference);
    // XP2 declaration 0x22eece0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d3e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

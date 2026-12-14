#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Policy_GovernmentExclusive_XP2 : public IProperties {
public:
    std::optional<std::string> m_GovernmentType{};
    std::optional<std::string> m_PolicyType{};

    // Linux XP2 RVA 0x2a80f40
    [[nodiscard]] const char* GetGovernmentType() const { return m_GovernmentType ? m_GovernmentType->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a80f10
    [[nodiscard]] const char* GetPolicyType() const { return m_PolicyType ? m_PolicyType->c_str() : nullptr; }

public:
    // XP2 declaration 0x2205830
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x2205890
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2241c20
    static void Construct();
    // XP2 declaration 0x2241c80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e990
    // XP2 declaration 0x227e9c0
    void Destruct();
    // XP2 declaration 0x22f0010
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d4b0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

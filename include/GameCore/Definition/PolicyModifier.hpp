#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class PolicyModifier : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x229a7e0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2241c10
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f0b30
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // XP2 declaration 0x2205730
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x2205750
    void SetPolicyType(const char * policyType);
    PolicyModifier();
    virtual ~PolicyModifier();
    // XP2 declaration 0x231d520
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_ModifierId;  // 0x18
    std::string m_PolicyType;  // 0x20
};

} // namespace GameCore::Definition

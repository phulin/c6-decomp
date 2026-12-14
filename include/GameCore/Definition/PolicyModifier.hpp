#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class PolicyModifier : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2205730
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x2205750
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2241bb0
    PolicyModifier();
    // XP2 declaration 0x2241c10
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e940
    // XP2 declaration 0x227e970
    virtual ~PolicyModifier();
    // XP2 declaration 0x229a7e0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22f0b30
    void SetCollectionIndex(uint32_t index);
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

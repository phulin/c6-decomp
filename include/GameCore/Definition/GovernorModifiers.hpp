#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class GovernorModifiers : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2236cc0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d58b0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // XP2 declaration 0x21fb840
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x21fb860
    void SetModifierId(const char * modifierId);
    GovernorModifiers();
    virtual ~GovernorModifiers();
    // XP2 declaration 0x231c5c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_GovernorType;  // 0x18
    std::string m_ModifierId;  // 0x20
};

} // namespace GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class CityEvent : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x210e150
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x210e160
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21eed40
    void SetEventType(const char * eventType);
    // XP2 declaration 0x2228420
    CityEvent();
    // XP2 declaration 0x2228460
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22798c0
    // XP2 declaration 0x22798f0
    virtual ~CityEvent();
    // XP2 declaration 0x22b53a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22b58c0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231b200
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b230
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_EventTypeHash;  // 0x18
    std::string m_EventType;  // 0x20
};

} // namespace GameCore::Definition

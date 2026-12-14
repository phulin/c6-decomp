#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class CityEvent : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x210e160
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2228460
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x210e150
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22b53a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22b58c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EventTypeHash; }

    // XP2 declaration 0x21eed40
    void SetEventType(const char * eventType);
    CityEvent();
    virtual ~CityEvent();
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

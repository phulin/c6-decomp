#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class AiEvent : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x23236f0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22214c0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2112150
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22a8760
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22a8c80
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EventTypeHash; }

    // XP2 declaration 0x21e8770
    void SetEventType(const char * eventType);
    AiEvent();
    virtual ~AiEvent();
    // XP2 declaration 0x231aa80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231aab0
    const char * GetTypeName() const;
    // XP2 declaration 0x26e6190
    const char * GetEventType() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_EventTypeHash;  // 0x18
    std::string m_EventType;  // 0x20
};

} // namespace GameCore::Definition

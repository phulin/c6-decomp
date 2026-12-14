#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class Calendar : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2228410
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b4b70
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22b50a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CalendarTypeHash; }

    // XP2 declaration 0x21eebc0
    void SetCalendarType(const char * calendarType);
    // XP2 declaration 0x21eec00
    void SetDescription(const char * description);
    Calendar();
    virtual ~Calendar();
    // XP2 declaration 0x231b1a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b1d0
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_CalendarTypeHash;  // 0x18
    std::string m_CalendarType;  // 0x20
    std::optional<std::string> m_Description;  // 0x28
};

} // namespace GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Calendar : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21eebc0
    void SetCalendarType(const char * calendarType);
    // XP2 declaration 0x21eec00
    void SetDescription(const char * description);
    // XP2 declaration 0x22283b0
    Calendar();
    // XP2 declaration 0x2228410
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2279870
    // XP2 declaration 0x22798a0
    virtual ~Calendar();
    // XP2 declaration 0x22b4b70
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22b50a0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231b1a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b1d0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CalendarTypeHash;  // 0x18
    String::Basic m_CalendarType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x28
};

} // namespace xp2::GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Calendar final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CalendarTypeHash;
    ::String::Basic m_CalendarType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
public:
    // XP2 declaration 0x22283b0
    Calendar() = default;
    // XP2 declaration 0x2279870
    // XP2 declaration 0x22798a0
    virtual ~Calendar();
    Calendar(const GameCore::Definition::Calendar &);
    Calendar(GameCore::Definition::Calendar &&);
    GameCore::Definition::Calendar & operator=(const GameCore::Definition::Calendar &);
    GameCore::Definition::Calendar & operator=(GameCore::Definition::Calendar &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2228410
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b4b70
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b50a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b1d0
    const char * GetTypeName() const;
    const char * GetCalendarType() const;
    uint32 GetCalendarTypeHash() const;
    // XP2 declaration 0x21eebc0
    void SetCalendarType(const char * calendarType);
    const char * GetDescription() const;
    // XP2 declaration 0x21eec00
    void SetDescription(const char * description);
    // XP2 declaration 0x231b1a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Calendar; }

namespace GameCore::Definition {

class CalendarCollectionBuilder {
public:
    // XP2 declaration 0x21eec60
    static GameCore::Definition::Calendar * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eed20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eed30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Calendar::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Calendar::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Calendar::GetTypeHash() const {
    return m_CalendarTypeHash;
}
namespace GameCore::Definition {
inline void Calendar::SetCalendarType(const char * calendarType) {
    if (calendarType) {
        m_CalendarType = calendarType;
        m_CalendarTypeHash = GameCore::Utilities::MakeHash(calendarType);
    } else {
        m_CalendarType.Empty();
        m_CalendarTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Calendar::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * CalendarCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Calendars";
}
}
namespace GameCore::Definition {
inline const char * CalendarCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CalendarType, Description FROM Calendars ORDER BY rowid";
}
}

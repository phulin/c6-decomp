#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Calendar.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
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

#pragma once
#include "GameCore/Definition/CityEvent.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::CityEvent::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::CityEvent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CityEvent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::CityEvent::GetTypeHash() const {
    return m_EventTypeHash;
}
namespace GameCore::Definition {
inline void CityEvent::SetEventType(const char * eventType) {
    if (eventType) {
        m_EventType = eventType;
        m_EventTypeHash = GameCore::Utilities::MakeHash(eventType);
    } else {
        m_EventType.Empty();
        m_EventTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void CityEvent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline CityEvent::~CityEvent() = default;
}

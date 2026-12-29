#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::AiEvent::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::AiEvent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AiEvent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::AiEvent::GetTypeHash() const {
    return m_EventTypeHash;
}
inline int32 GameCore::Definition::AiEvent::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline void AiEvent::SetEventType(const char * eventType) {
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
inline void AiEvent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * AiEvent::GetTypeName() const {
    return m_EventType.c_str();
}
}
namespace GameCore::Definition {
inline const char * AiEvent::GetEventType() const {
    return m_EventType.c_str();
}
}
namespace GameCore::Definition {
}

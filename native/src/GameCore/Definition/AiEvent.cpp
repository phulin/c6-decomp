#include "String/BasicT.inl"
#include "GameCore/Definition/AiEvent.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2112150
uint32 GameCore::Definition::AiEvent::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x22214c0
void GameCore::Definition::AiEvent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22a8760
void GameCore::Definition::AiEvent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22a8c80
uint32 GameCore::Definition::AiEvent::GetTypeHash() const {
    return m_EventTypeHash;
}

// Linux XP2 RVA 0x23236f0
int32 GameCore::Definition::AiEvent::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8770
void AiEvent::SetEventType(const char * eventType) {
    if (eventType) {
        m_EventType = eventType;
        m_EventTypeHash = GameCore::Utilities::MakeHash(eventType);
    } else {
        m_EventType.Empty();
        m_EventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231aa80
void AiEvent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231aab0
const char * AiEvent::GetTypeName() const {
    return m_EventType.c_str();
}

// Linux XP2 RVA 0x26e6190
const char * AiEvent::GetEventType() const {
    return m_EventType.c_str();
}

// Linux XP2 RVA 0x2221480
AiEvent::AiEvent() = default;

// Linux XP2 RVA 0x22783f0
// Linux XP2 RVA 0x2278420
AiEvent::~AiEvent() = default;

} // namespace GameCore::Definition

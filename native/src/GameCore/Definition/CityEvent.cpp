#include "String/BasicT.inl"
#include "GameCore/Definition/CityEvent.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x210e150
uint32 GameCore::Definition::CityEvent::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x210e160
int32 GameCore::Definition::CityEvent::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2228460
void GameCore::Definition::CityEvent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22b53a0
void GameCore::Definition::CityEvent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22b58c0
uint32 GameCore::Definition::CityEvent::GetTypeHash() const {
    return m_EventTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eed40
void CityEvent::SetEventType(const char * eventType) {
    if (eventType) {
        m_EventType = eventType;
        m_EventTypeHash = GameCore::Utilities::MakeHash(eventType);
    } else {
        m_EventType.Empty();
        m_EventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231b200
void CityEvent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b230
const char * CityEvent::GetTypeName() const {
    return m_EventType.c_str();
}

// Linux XP2 RVA 0x2228420
CityEvent::CityEvent() = default;

// Linux XP2 RVA 0x22798c0
// Linux XP2 RVA 0x22798f0
CityEvent::~CityEvent() = default;

} // namespace GameCore::Definition

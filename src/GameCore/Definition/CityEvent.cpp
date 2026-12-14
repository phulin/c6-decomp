#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eed40
void CityEvent::SetEventType(const char* eventType) {
    m_EventType = eventType ? eventType : "";
    m_EventTypeHash = eventType ? GameCore::Utilities::MakeHash(eventType) : 0;
}

// Linux XP2 RVA 0x2228420
CityEvent::CityEvent() = default;

// Linux XP2 RVA 0x22798c0
// Linux XP2 RVA 0x22798f0
CityEvent::~CityEvent() = default;

// Linux XP2 RVA 0x231b200
void CityEvent::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b230
const char* CityEvent::GetTypeName() const {
    return m_EventType.c_str();
}

} // namespace GameCore::Definition

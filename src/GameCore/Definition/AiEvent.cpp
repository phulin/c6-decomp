#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8770
void AiEvent::SetEventType(const char* eventType) {
    m_EventType = eventType ? eventType : "";
    m_EventTypeHash = eventType ? GameCore::Utilities::MakeHash(eventType) : 0;
}

// Linux XP2 RVA 0x2221480
AiEvent::AiEvent() = default;

// Linux XP2 RVA 0x22783f0
// Linux XP2 RVA 0x2278420
AiEvent::~AiEvent() = default;

// Linux XP2 RVA 0x231aa80
void AiEvent::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231aab0
const char* AiEvent::GetTypeName() const {
    return m_EventType.c_str();
}

// Linux XP2 RVA 0x26e6190
const char* AiEvent::GetEventType() const {
    return m_EventType.c_str();
}

} // namespace GameCore::Definition

#include "String/BasicT.inl"
#include "GameCore/Definition/AiEvent.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/AiEvent.cpp.h"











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









} // namespace GameCore::Definition

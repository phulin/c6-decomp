#include "String/BasicT.inl"
#include "GameCore/Definition/CityEvent.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/CityEvent.cpp.h"



// Linux XP2 RVA 0x210e160
int32 GameCore::Definition::CityEvent::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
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



// Linux XP2 RVA 0x231b230
const char * CityEvent::GetTypeName() const {
    return m_EventType.c_str();
}



} // namespace GameCore::Definition

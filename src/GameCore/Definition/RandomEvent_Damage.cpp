#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/RandomEvent_Damage.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomEvent_Damage.cpp.h"



























namespace GameCore::Definition {

// Linux XP2 RVA 0x2208ca0
void RandomEvent_Damage::SetDamageType(const char * damageType) {
    if (damageType) {
        m_DamageType = damageType;
        m_DamageTypeHash = GameCore::Utilities::MakeHash(damageType);
    } else {
        m_DamageType.Empty();
        m_DamageTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2208ce0
void RandomEvent_Damage::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}















} // namespace GameCore::Definition

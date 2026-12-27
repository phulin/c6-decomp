#include "String/BasicT.inl"
#include "GameCore/Definition/RandomEvent_DamagedUnit.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomEvent_DamagedUnit.cpp.h"





namespace GameCore::Definition {

// Linux XP2 RVA 0x2208fb0
void RandomEvent_DamagedUnit::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2208ff0
void RandomEvent_DamagedUnit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}





} // namespace GameCore::Definition

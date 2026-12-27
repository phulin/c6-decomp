#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/MapTemperature.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/MapTemperature.cpp.h"







namespace GameCore::Definition {









// Linux XP2 RVA 0x231ced0
const char * MapTemperature::GetTypeName() const {
    return m_MapTemperatureType.c_str();
}









} // namespace GameCore::Definition

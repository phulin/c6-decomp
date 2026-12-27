#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/EmergencyBuff.cpp.h"







namespace GameCore::Definition {

// Linux XP2 RVA 0x21f65b0
void EmergencyBuff::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}















} // namespace GameCore::Definition

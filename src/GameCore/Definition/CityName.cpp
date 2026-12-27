#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/CityName.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/CityName.cpp.h"









namespace GameCore::Definition {



// Linux XP2 RVA 0x21eee40
void CityName::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) m_CivilizationType = civilizationType;
    else m_CivilizationType.Clear();
}

// Linux XP2 RVA 0x21eeea0
void CityName::SetContinentType(const char * continentType) {
    if (continentType) m_ContinentType = continentType;
    else m_ContinentType.Clear();
}

// Linux XP2 RVA 0x21eef00
void CityName::SetLeaderType(const char * leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.Clear();
}







} // namespace GameCore::Definition

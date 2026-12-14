#include "GameCore/Definition/CityName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eee20
void CityName::SetCityName(const char* cityName) {
    m_CityName = cityName ? cityName : "";
}

// Linux XP2 RVA 0x21eee40
void CityName::SetCivilizationType(const char* civilizationType) {
    if (civilizationType) m_CivilizationType = civilizationType;
    else m_CivilizationType.reset();
}

// Linux XP2 RVA 0x21eeea0
void CityName::SetContinentType(const char* continentType) {
    if (continentType) m_ContinentType = continentType;
    else m_ContinentType.reset();
}

// Linux XP2 RVA 0x21eef00
void CityName::SetLeaderType(const char* leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.reset();
}

// Linux XP2 RVA 0x2228470
CityName::CityName() = default;

// Linux XP2 RVA 0x2279910
// Linux XP2 RVA 0x2279950
CityName::~CityName() = default;

// Linux XP2 RVA 0x231b260
void CityName::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition

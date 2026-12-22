#include "GameCore/Player/Cities.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 15;

// Linux XP2 RVA 0x2a579d0
OStream& operator<<(OStream& stream, const GameCore::Player::Cities& value) {
    stream << CurrentVersion;
    stream << value.m_kCities;
    stream << value.m_bCitiesFreshWaterHousingBonus;
    stream << value.m_iCityUrbanDefenses;
    stream << value.m_eHomeContinent;
    stream << value.m_aeSettledContinents;
    stream << value.m_uiPeakCities;
    stream << value.m_iExtraStartingPopulationOffHomeContinent;
    stream << value.m_iPopulationAfterConquest;
    stream << value.m_bannedBuildings;
    stream << value.m_bannedDistricts;
    stream << value.m_bannedDistrictBuildings;
    stream << value.m_bannedProjects;
    stream << value.m_buildingBuildOverrides;
    return stream;
}

} // namespace Serialization

#include "GameCore/City/CityReligiousPressure.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x271fbf0
c6::FixedPointT<8> CityReligiousPressure::GetReligiousPressureTotal() const {
    return {static_cast<int>(static_cast<unsigned>(xReligiousPressureFromCity.raw) + xReligiousPressureFromTrade.raw)};
}

// Linux XP2 RVA 0x28c53a0
CityReligiousPressure::CityReligiousPressure() = default;

// Linux XP2 RVA 0x28c5ab0
CityReligiousPressure::CityReligiousPressure(const GameCore::City::CityReligiousPressure &) = default;

// Linux XP2 RVA 0x28c5c10
CityReligiousPressure::CityReligiousPressure(GameCore::City::CityReligiousPressure &&) = default;

// Linux XP2 RVA 0x28c5c60
GameCore::City::CityReligiousPressure & CityReligiousPressure::operator=(const GameCore::City::CityReligiousPressure &) = default;

// Linux XP2 RVA 0x28c5df0
GameCore::City::CityReligiousPressure & CityReligiousPressure::operator=(GameCore::City::CityReligiousPressure &&) = default;

} // namespace GameCore::City

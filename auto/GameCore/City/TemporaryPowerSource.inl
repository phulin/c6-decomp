#pragma once
#include "GameCore/City/TemporaryPowerSource.hpp"
namespace GameCore::City {
inline TemporaryPowerSource::TemporaryPowerSource(GameCore::FixedPoint xAmount, GameCore::ResourceTypes eSource, GameCore::Player::CityID kFromCity)
    : m_xAmount(xAmount), m_eSource(eSource), m_kFromCity(kFromCity) {}
}
namespace GameCore::City {
inline TemporaryPowerSource::TemporaryPowerSource()
    : TemporaryPowerSource(FixedPoint(0), ResourceTypes::NO_RESOURCE, Player::CityID()) {}
}

#pragma once
#include "GameCore/City/GeneratedPowerSource.hpp"
namespace GameCore::City {
inline GeneratedPowerSource::GeneratedPowerSource(GameCore::FixedPoint xAmount, GameCore::ResourceTypes eSource, GameCore::FixedPoint xSourceConsumed, GameCore::Player::CityID kToCity, GameCore::PlotCoord kLocation)
    : m_xAmount(xAmount), m_eSource(eSource), m_xSourceConsumed(xSourceConsumed), m_kToCity(kToCity), m_kLocation(kLocation) {}
}
namespace GameCore::City {
inline GeneratedPowerSource::GeneratedPowerSource()
    : GeneratedPowerSource(FixedPoint(0), ResourceTypes::NO_RESOURCE, FixedPoint(0), Player::CityID(), PlotCoord()) {}
}

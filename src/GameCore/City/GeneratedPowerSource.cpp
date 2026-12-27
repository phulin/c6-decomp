#include "GameCore/Player/ComponentID.inl"
#include "FixedPointT.inl"
#include "GameCore/City/GeneratedPowerSource.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28c0480
GeneratedPowerSource::GeneratedPowerSource(GameCore::FixedPoint xAmount, GameCore::ResourceTypes eSource, GameCore::FixedPoint xSourceConsumed, GameCore::Player::CityID kToCity, GameCore::PlotCoord kLocation)
    : m_xAmount(xAmount), m_eSource(eSource), m_xSourceConsumed(xSourceConsumed), m_kToCity(kToCity), m_kLocation(kLocation) {}

// Linux XP2 RVA 0x28c1b20
GeneratedPowerSource::GeneratedPowerSource()
    : GeneratedPowerSource(FixedPoint(0), ResourceTypes::NO_RESOURCE, FixedPoint(0), Player::CityID(), PlotCoord()) {}

} // namespace GameCore::City

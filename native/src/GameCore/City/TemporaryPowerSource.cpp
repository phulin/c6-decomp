#include "GameCore/Player/ComponentID.inl"
#include "FixedPointT.inl"
#include "GameCore/City/TemporaryPowerSource.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28c0200
TemporaryPowerSource::TemporaryPowerSource(GameCore::FixedPoint xAmount, GameCore::ResourceTypes eSource, GameCore::Player::CityID kFromCity)
    : m_xAmount(xAmount), m_eSource(eSource), m_kFromCity(kFromCity) {}

// Linux XP2 RVA 0x28c10d0
TemporaryPowerSource::TemporaryPowerSource()
    : TemporaryPowerSource(FixedPoint(0), ResourceTypes::NO_RESOURCE, Player::CityID()) {}

} // namespace GameCore::City

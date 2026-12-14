#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityPower::Reflection {

class GeneratedPowerSource1 {
public:
    GeneratedPowerSource1(const GeneratedPowerSource1&);
    GeneratedPowerSource1();
    GeneratedPowerSource1& operator=(const GeneratedPowerSource1&);
    GeneratedPowerSource1(GeneratedPowerSource1&&);
    GeneratedPowerSource1& operator=(GeneratedPowerSource1&&);
    FixedPointT<8> m_xAmount;  // 0x0
    GameCore::ResourceTypes m_eSource;  // 0x4
    FixedPointT<8> m_xSourceConsumed;  // 0x8
    alignas(8) GameCore::Player::CityID m_kToCity;  // 0x10
    Simulation::PlotCoord m_kLocation = Simulation::PlotCoord::Default();  // 0x18
};

} // namespace GameCore::CityPower::Reflection

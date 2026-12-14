#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Map/IInstance.hpp"

namespace GameCore::CityPower::Reflection {

class FreePowerSource1 {
public:
    FreePowerSource1(const FreePowerSource1&);
    FreePowerSource1();
    FreePowerSource1& operator=(const FreePowerSource1&);
    FreePowerSource1(FreePowerSource1&&);
    FreePowerSource1& operator=(FreePowerSource1&&);
    FixedPointT<8> m_xAmount;  // 0x0
    GameCore::FreePowerSourceTypes m_eSource;  // 0x4
    int m_iNumUniqueSources;  // 0x8
    Simulation::PlotCoord m_kLocation = Simulation::PlotCoord::Default();  // 0xc
};

} // namespace GameCore::CityPower::Reflection

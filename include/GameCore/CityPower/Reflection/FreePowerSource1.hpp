#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"
#include "c6/geometry.hpp"

namespace GameCore::CityPower::Reflection {

class FreePowerSource1 {
public:
    FreePowerSource1(const FreePowerSource1&);
    FreePowerSource1();
    FreePowerSource1& operator=(const FreePowerSource1&);
    FreePowerSource1(FreePowerSource1&&);
    FreePowerSource1& operator=(FreePowerSource1&&);
    c6::FixedPointT<8> m_xAmount;  // 0x0
    GameCore::FreePowerSourceTypes m_eSource;  // 0x4
    int m_iNumUniqueSources;  // 0x8
    c6::PlotCoord m_kLocation = c6::PlotCoord::Default();  // 0xc
};

} // namespace GameCore::CityPower::Reflection

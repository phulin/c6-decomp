#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"

namespace GameCore::PlayerTreasury::Reflection {

class Variants1 {
public:
    Variants1();
    Variants1& operator=(const Variants1&);

    c6::FixedPointT<8> m_xGoldBalance;  // 0x0
    int m_iBuildingMaintenance;  // 0x4
    int m_iDistrictMaintenance;  // 0x8
    int m_iUnitMaintenance;  // 0xc
    int m_iUnitMaintenanceDiscountPerUnit;  // 0x10
    int m_iWMDMaintenance;  // 0x14
};

} // namespace GameCore::PlayerTreasury::Reflection

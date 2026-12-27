#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"

namespace GameCore::PlayerTreasury::Reflection {

struct Variants1 {
    GameCore::FixedPoint m_xGoldBalance;
    int m_iBuildingMaintenance;
    int m_iDistrictMaintenance;
    int m_iUnitMaintenance;
    int m_iUnitMaintenanceDiscountPerUnit;
    int m_iWMDMaintenance;
};

} // namespace GameCore::PlayerTreasury::Reflection

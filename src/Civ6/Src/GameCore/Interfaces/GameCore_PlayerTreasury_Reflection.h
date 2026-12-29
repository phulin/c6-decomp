#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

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

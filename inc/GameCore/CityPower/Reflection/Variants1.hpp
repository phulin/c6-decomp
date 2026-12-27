#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"

namespace GameCore::CityPower::Reflection {

struct Variants1 {
    GameCore::FixedPoint m_xFreePower;
    GameCore::FixedPoint m_xTemporaryPower;
    GameCore::FixedPoint m_xRequiredPower;
    bool m_bFullyPowered;
    bool m_bFullyPoweredByActiveProject;
};

} // namespace GameCore::CityPower::Reflection

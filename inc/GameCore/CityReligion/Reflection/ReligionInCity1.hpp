#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/ReligionTypes.hpp"

namespace GameCore::CityReligion::Reflection {

struct ReligionInCity1 {
    GameCore::ReligionTypes m_eReligion;
    int m_iFollowers;
    GameCore::FixedPoint m_xPressure;
};

} // namespace GameCore::CityReligion::Reflection

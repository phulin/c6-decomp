#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/BeliefTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/ReligionTypes.hpp"

namespace GameCore::CityReligion::Reflection {

struct Variants1 {
    GameCore::ReligionTypes m_eMajorityReligion;
    GameCore::BeliefTypes m_eActivePantheon;
    GameCore::FixedPoint m_xPressureFromCity;
    GameCore::ReligionTypes m_eNextReligion;
    int m_iTurnsToNextReligion;
};

} // namespace GameCore::CityReligion::Reflection

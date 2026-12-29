#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::CityReligion::Reflection {

struct Variants1 {
    GameCore::ReligionTypes m_eMajorityReligion;
    GameCore::BeliefTypes m_eActivePantheon;
    GameCore::FixedPoint m_xPressureFromCity;
    GameCore::ReligionTypes m_eNextReligion;
    int m_iTurnsToNextReligion;
};

} // namespace GameCore::CityReligion::Reflection

namespace GameCore::CityReligion::Reflection {

struct ReligionInCity1 {
    GameCore::ReligionTypes m_eReligion;
    int m_iFollowers;
    GameCore::FixedPoint m_xPressure;
};

} // namespace GameCore::CityReligion::Reflection

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::CityReligion::Reflection {

struct CityReligiousPressure {
    GameCore::Player::CityID kCityID;
    GameCore::ReligionTypes eReligionType;
    GameCore::FixedPoint xReligiousPressureTotal;
    GameCore::FixedPoint xReligiousPressureFromCity;
    GameCore::FixedPoint xReligiousPressureFromTrade;
};

} // namespace GameCore::CityReligion::Reflection

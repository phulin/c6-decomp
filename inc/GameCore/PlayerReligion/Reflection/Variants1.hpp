#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/BeliefTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/ReligionTypes.hpp"

namespace GameCore::PlayerReligion::Reflection {

struct Variants1 {
    GameCore::FixedPoint m_xFaithYield;
    GameCore::FixedPoint m_xFaithBalance;
    GameCore::ReligionTypes m_eReligion;
    GameCore::BeliefTypes m_ePantheonBelief;
    bool m_bHasReligiousFoundingUnit;
    bool m_bHasLaunchedInquisition;
    GameCore::ReligionTypes m_eReligionMajorityOfCities;
    int m_iGetNumBeliefsEarned;
    GameCore::Player::CityID m_iHolyCityID;
    bool m_bCanCreatePantheon;
    bool operator==(const GameCore::PlayerReligion::Reflection::Variants1 &) const;
};

} // namespace GameCore::PlayerReligion::Reflection

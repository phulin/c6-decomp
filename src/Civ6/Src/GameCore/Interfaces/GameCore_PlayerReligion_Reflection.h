#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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

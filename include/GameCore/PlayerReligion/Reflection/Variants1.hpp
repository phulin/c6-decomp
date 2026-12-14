#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::PlayerReligion::Reflection {

class Variants1 {
public:
    Variants1();
    // XP2 declaration 0x27e5aa0
    Variants1& operator=(const Variants1&);

    c6::FixedPointT<8> m_xFaithYield;  // 0x0
    c6::FixedPointT<8> m_xFaithBalance;  // 0x4
    GameCore::ReligionTypes m_eReligion;  // 0x8
    GameCore::BeliefTypes m_ePantheonBelief;  // 0xc
    bool m_bHasReligiousFoundingUnit;  // 0x10
    bool m_bHasLaunchedInquisition;  // 0x11
    GameCore::ReligionTypes m_eReligionMajorityOfCities;  // 0x14
    int m_iGetNumBeliefsEarned;  // 0x18
    alignas(8) GameCore::Player::CityID m_iHolyCityID;  // 0x20
    bool m_bCanCreatePantheon;  // 0x28
};

} // namespace GameCore::PlayerReligion::Reflection

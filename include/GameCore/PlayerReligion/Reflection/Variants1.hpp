#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::PlayerReligion::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27e5a80
    Variants1();
    // XP2 declaration 0x27e5aa0
    GameCore::PlayerReligion::Reflection::Variants1 & operator=(const GameCore::PlayerReligion::Reflection::Variants1 &);
private:
    GameCore::FixedPoint m_xFaithYield;  // 0x0
    GameCore::FixedPoint m_xFaithBalance;  // 0x4
    GameCore::ReligionTypes m_eReligion;  // 0x8
    GameCore::BeliefTypes m_ePantheonBelief;  // 0xc
    bool m_bHasReligiousFoundingUnit;  // 0x10
    bool m_bHasLaunchedInquisition;  // 0x11
    GameCore::ReligionTypes m_eReligionMajorityOfCities;  // 0x14
    int m_iGetNumBeliefsEarned;  // 0x18
    GameCore::Player::CityID m_iHolyCityID;  // 0x20
    bool m_bCanCreatePantheon;  // 0x28
};

} // namespace GameCore::PlayerReligion::Reflection

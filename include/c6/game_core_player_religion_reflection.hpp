#pragma once

#if 0 // XP2 scaffold
// GameCore::PlayerReligion::Reflection::Variants1
namespace GameCore::PlayerReligion::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x27e5a80
    Variants1();
    // XP2 declaration 0x27e5aa0
    GameCore::PlayerReligion::Reflection::Variants1 & operator=(const GameCore::PlayerReligion::Reflection::Variants1 &);
    GameCore::FixedPoint m_xFaithYield;  // offset 0x0
    GameCore::FixedPoint m_xFaithBalance;  // offset 0x4
    GameCore::ReligionTypes m_eReligion;  // offset 0x8
    GameCore::BeliefTypes m_ePantheonBelief;  // offset 0xc
    bool m_bHasReligiousFoundingUnit;  // offset 0x10
    bool m_bHasLaunchedInquisition;  // offset 0x11
    GameCore::ReligionTypes m_eReligionMajorityOfCities;  // offset 0x14
    int m_iGetNumBeliefsEarned;  // offset 0x18
    GameCore::Player::CityID m_iHolyCityID;  // offset 0x20
    bool m_bCanCreatePantheon;  // offset 0x28
    // No separate body
    bool operator==(const GameCore::PlayerReligion::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold

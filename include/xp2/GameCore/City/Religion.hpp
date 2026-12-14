#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Religion {
public:
    // XP2 declaration 0x271fac0
    GameCore::ReligionTypes GetNextReligion() const;
    // XP2 declaration 0x271fad0
    int GetTurnsToNextReligion() const;
    // XP2 declaration 0x28af250
    GameCore::City::Religion & operator=(const GameCore::City::Religion &);
    // XP2 declaration 0x28c2c50
    ~Religion();
    // XP2 declaration 0x28c2d40
    void DoFoundCity();
    // XP2 declaration 0x28c3ef0
    GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const;
    // XP2 declaration 0x28c3fe0
    void GetReligiousPressureBreakdown(GameCore::City::CityReligiousPressureList & vBreakdown) const;
    // XP2 declaration 0x28c4dc0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pCity;  // 0x0
    GameCore::ReligionTypes m_eMajorityReligion;  // 0x8
    GameCore::City::ReligionInCityList m_ReligionStatus;  // 0x10
    GameCore::ReligionTypes m_ePreviousRealReligion;  // 0xc8
    GameCore::ReligionTypes m_eNextReligion;  // 0xcc
    int m_iTurnsToNextReligion;  // 0xd0
    int m_iPressureModifier;  // 0xd4
    int m_iReligiousCombatBonus;  // 0xd8
    int m_iExtraReligiousHeal;  // 0xdc
    bool m_bReligionIgnorePressure;  // 0xe0
    bool m_bReligionIgnoreCombat;  // 0xe1
    int m_iNumExtraPromotions;  // 0xe4
};

} // namespace xp2::GameCore::City

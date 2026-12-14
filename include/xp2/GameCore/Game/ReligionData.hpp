#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class ReligionData {
public:
    // XP2 declaration 0x28c56a0
    ~ReligionData();
    // XP2 declaration 0x2a159f0
    String::Basic GetName() const;
    // XP2 declaration 0x2a15b00
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2a19de0
    GameCore::Game::ReligionData & operator=(GameCore::Game::ReligionData &&);
    // XP2 declaration 0x2a1b070
    GameCore::Game::ReligionData & operator=(const GameCore::Game::ReligionData &);
private:
    GameCore::ReligionTypes m_eReligion;  // 0x0
    GameCore::PlayerTypes m_eFounder;  // 0x4
    int m_iTurnFounded;  // 0x8
    GameCore::PlotCoord m_kHolyCityCoord;  // 0xc
    String::Basic m_szCustomName;  // 0x18
    GameCore::Game::BeliefList m_Beliefs;  // 0x20
    GameCore::Game::ReligiousBuildingList m_BuildingsEnabled;  // 0x40
    GameCore::Game::ReligiousUnitList m_UnitsEnabled;  // 0x60
    int m_iAnyoneCondemnsFavor;  // 0x80
    bool m_bCondemnProhibited;  // 0x84
    bool m_bAutoSpreadsToNewCities;  // 0x85
    bool m_bAwardsEnvoy;  // 0x86
    int m_iAwardsEnvoyReligiousPressure;  // 0x88
};

} // namespace xp2::GameCore::Game

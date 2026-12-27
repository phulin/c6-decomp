#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/BeliefTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Game/BeliefList.hpp"
#include "GameCore/Game/ReligiousBuildingList.hpp"
#include "GameCore/Game/ReligiousUnitList.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Game {

class ReligionData {
public:
    GameCore::ReligionTypes m_eReligion;
    GameCore::PlayerTypes m_eFounder;
    int m_iTurnFounded;
    GameCore::PlotCoord m_kHolyCityCoord;
    ::String::Basic m_szCustomName;
    GameCore::Game::BeliefList m_Beliefs;
    GameCore::Game::ReligiousBuildingList m_BuildingsEnabled;
    GameCore::Game::ReligiousUnitList m_UnitsEnabled;
    int m_iAnyoneCondemnsFavor;
    bool m_bCondemnProhibited;
    bool m_bAutoSpreadsToNewCities;
    bool m_bAwardsEnvoy;
    int m_iAwardsEnvoyReligiousPressure;
    // XP2 declaration 0x2a15870
    ReligionData();
    // XP2 declaration 0x2a15920
    ReligionData(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes eFounder, bool bPantheon);
    // XP2 declaration 0x2a159f0
    ::String::Basic GetName() const;
    // XP2 declaration 0x2645840
    int GetNumBeliefs() const;
    // XP2 declaration 0x2a15aa0
    int HasBelief(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2a15a90
    void SetCustomName(::String::Basic szName);
    // XP2 declaration 0x2d9e7b0
    bool IsAutoSpreadsToNewCities() const;
    // XP2 declaration 0x2422250
    void SetAutoSpreadsToNewCities(bool bNewValue);
    // XP2 declaration 0x2d930b0
    bool IsAnyoneCondemns() const;
    // XP2 declaration 0x2d930d0
    int GetAnyoneCondemnsFavor() const;
    // XP2 declaration 0x242afd0
    void ChangeAnyoneCondemnsFavor(int iDelta);
    // XP2 declaration 0x2d930c0
    bool IsCondemnProhibited() const;
    // XP2 declaration 0x242b5e0
    void SetCondemnProhibited(bool bNewValue);
    // XP2 declaration 0x28c5460
    bool IsAwardsEnvoy() const;
    // XP2 declaration 0x2422200
    void SetAwardsEnvoy(bool bNewValue);
    // XP2 declaration 0x2b25b20
    int GetAwardsEnvoyReligiousPressure() const;
    // XP2 declaration 0x2428e70
    void SetAwardsEnvoyReligiousPressure(int iNewValue);
    // XP2 declaration 0x2a15b00
    AutoVariableString toString() const;
};

} // namespace GameCore::Game

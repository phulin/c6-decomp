#pragma once

#include "Libraries.hpp"

#include "GameCore/GovernorTypes.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Governor::Reflection {

struct Variants1 {
    int m_iGovernorID;
    GameCore::GovernorTypes m_eGovernorType;
    ::String::Basic m_sGovernorName;
    GameCore::Player::CityID m_AssignedCityID;
    GameCore::PlayerTypes m_eOwningPlayer;
    int m_iTurnsOnSite;
    int m_iCulturalPressure;
    bool m_bIsEstablished;
    bool m_bGovernCityState;
    bool m_bAssignToMajor;
    int m_iTurnsToEstablish;
    int m_iNeutralizedTurns;
    bool operator==(const GameCore::Governor::Reflection::Variants1 &) const;
};

} // namespace GameCore::Governor::Reflection

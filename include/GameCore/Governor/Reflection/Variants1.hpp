#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

#include <string>

namespace GameCore::Governor::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x276d020 0x276d060 0x27d8520 0x27d86d0 0x27d8940 0x27d8a40
class Variants1 {
public:
    int m_iGovernorID;  // 0x0
    GameCore::GovernorTypes m_eGovernorType;  // 0x4
    std::string m_sGovernorName;  // 0x8
    GameCore::Player::CityID m_AssignedCityID;  // 0x10
    GameCore::PlayerTypes m_eOwningPlayer;  // 0x18
    int m_iTurnsOnSite;  // 0x1c
    int m_iCulturalPressure;  // 0x20
    bool m_bIsEstablished;  // 0x24
    bool m_bGovernCityState;  // 0x25
    bool m_bAssignToMajor;  // 0x26
    int m_iTurnsToEstablish;  // 0x28
    int m_iNeutralizedTurns;  // 0x2c
};

} // namespace GameCore::Governor::Reflection

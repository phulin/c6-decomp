#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Governor::Reflection {

struct Constants1 {
    uint m_id;
    GameCore::GovernorTypes m_eTypeIndex;
    GameCore::PlayerTypes m_eOriginalOwner;
};

} // namespace GameCore::Governor::Reflection

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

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

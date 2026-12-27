#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::City::Reflection {

struct Variants1 {
    GameCore::PlayerTypes m_eOwner;
    GameCore::PlayerTypes m_eOwnerBeforeOccupation;
    int m_iPopulation;
    ::String::Basic m_szName;
    bool m_bCapital;
    bool m_bDelayedDeath;
    bool m_bTransferring;
    bool m_bOccupied;
    bool operator==(const GameCore::City::Reflection::Variants1 &) const;
};

} // namespace GameCore::City::Reflection

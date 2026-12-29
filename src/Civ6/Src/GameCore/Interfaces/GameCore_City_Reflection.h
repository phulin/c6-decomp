#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City::Reflection {

struct Constants1 {
    uint m_id;
    GameCore::PlotCoord m_kLocation;
    GameCore::PlayerTypes m_eOriginalOwner;
    bool m_bOriginalCapital;
    bool operator==(const GameCore::City::Reflection::Constants1 &) const;
};

} // namespace GameCore::City::Reflection

#include "CivTech/Libs/String/Common/String_Basic.h"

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

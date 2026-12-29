#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::District::Reflection {

struct Constants1 {
    uint m_id;
    GameCore::PlotCoord m_kLocation;
    GameCore::DistrictTypes m_eDistrictType;
    bool m_bIsCityCenter;
    bool operator==(const GameCore::District::Reflection::Constants1 &) const;
};

} // namespace GameCore::District::Reflection

namespace GameCore::Player { class ComponentID; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::District::Reflection {

using ComponentIDArray = ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::District::Reflection

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

namespace GameCore::District::Reflection {

struct Variants1 {
    GameCore::PlayerTypes m_eOwner;
    GameCore::IDType m_iCityID;
    int m_iGarrisonDamage;
    int m_iOuterDefensesDamage;
    int m_iRemainingAttacks;
    int m_iExtraRegionalRange;
    int m_iExtraRegionalEntertainment;
    bool m_bIsComplete;
    bool m_bIsPillaged;
    bool m_bUnderSiege;
    int m_iAirSlots;
    GameCore::District::Reflection::ComponentIDArray m_aChildUnits;
    bool operator==(const GameCore::District::Reflection::Variants1 &) const;
};

} // namespace GameCore::District::Reflection

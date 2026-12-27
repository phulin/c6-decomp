#pragma once

#include "Libraries.hpp"

#include "GameCore/District/Reflection/ComponentIDArray.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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

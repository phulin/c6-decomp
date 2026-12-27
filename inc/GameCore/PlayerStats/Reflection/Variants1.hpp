#pragma once

#include "Libraries.hpp"

#include "GameAttribute.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::PlayerStats::Reflection {

struct Variants1 {
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_viNumProjectsAdvanced;
    int m_iNumTechsResearched;
    int m_iNumCivicsCompleted;
    int m_iMilitaryStrength;
    int m_iMilitaryStrengthWithoutTreasury;
    int m_iNumCitiesFollowingReligion;
    GameAttribute m_xTourism;
    bool operator==(const GameCore::PlayerStats::Reflection::Variants1 &) const;
};

} // namespace GameCore::PlayerStats::Reflection

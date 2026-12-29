#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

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

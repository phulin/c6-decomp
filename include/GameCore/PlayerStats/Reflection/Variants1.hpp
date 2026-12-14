#pragma once

#include "xp2/types.hpp"
#include "GameAttribute.hpp"
#include "Types/Vector.hpp"

namespace GameCore::PlayerStats::Reflection {

class Variants1 {
public:
    Variants1();
    ~Variants1();
    Variants1& operator=(const Variants1&);
    Variants1(Variants1&&);
    Variants1(const Variants1&);

    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> m_viNumProjectsAdvanced;  // 0x0
    int m_iNumTechsResearched;  // 0x18
    int m_iNumCivicsCompleted;  // 0x1c
    int m_iMilitaryStrength;  // 0x20
    int m_iMilitaryStrengthWithoutTreasury;  // 0x24
    int m_iNumCitiesFollowingReligion;  // 0x28
    ::GameAttribute m_xTourism;  // 0x30
};

} // namespace GameCore::PlayerStats::Reflection

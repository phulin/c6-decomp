#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::PlayerStats::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27ea810
    Variants1();
    // XP2 declaration 0x27ea870
    ~Variants1();
    // XP2 declaration 0x27ea890
    GameCore::PlayerStats::Reflection::Variants1 & operator=(const GameCore::PlayerStats::Reflection::Variants1 &);
    // XP2 declaration 0x27eb450
    Variants1(GameCore::PlayerStats::Reflection::Variants1 &&);
    // XP2 declaration 0x27ebac0
    Variants1(const GameCore::PlayerStats::Reflection::Variants1 &);
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_viNumProjectsAdvanced;  // 0x0
    int m_iNumTechsResearched;  // 0x18
    int m_iNumCivicsCompleted;  // 0x1c
    int m_iMilitaryStrength;  // 0x20
    int m_iMilitaryStrengthWithoutTreasury;  // 0x24
    int m_iNumCitiesFollowingReligion;  // 0x28
    xp2::Type<"GameAttribute"> m_xTourism;  // 0x30
};

} // namespace xp2::GameCore::PlayerStats::Reflection

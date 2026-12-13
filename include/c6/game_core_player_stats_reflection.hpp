#pragma once

#if 0 // XP2 scaffold
// GameCore::PlayerStats::Reflection::Variants1
namespace GameCore::PlayerStats::Reflection {
struct Variants1 {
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
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_viNumProjectsAdvanced;  // offset 0x0
    int m_iNumTechsResearched;  // offset 0x18
    int m_iNumCivicsCompleted;  // offset 0x1c
    int m_iMilitaryStrength;  // offset 0x20
    int m_iMilitaryStrengthWithoutTreasury;  // offset 0x24
    int m_iNumCitiesFollowingReligion;  // offset 0x28
    GameAttribute m_xTourism;  // offset 0x30
    // No separate body
    bool operator==(const GameCore::PlayerStats::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold

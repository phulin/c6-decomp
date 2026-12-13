#pragma once

#if 0 // XP2 scaffold
// GameCore::PlayerGreatPeoplePoints::Reflection::Variants1
namespace GameCore::PlayerGreatPeoplePoints::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x27dafb0
    Variants1();
    // XP2 declaration 0x27dafe0
    ~Variants1();
    // XP2 declaration 0x27db000
    GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 & operator=(const GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 &);
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_axPointsTotal;  // offset 0x0
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_axPointsPerTurn;  // offset 0x18
    // No separate body
    bool operator==(const GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold

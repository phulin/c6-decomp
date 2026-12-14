#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Emergency::Reflection {

class Status1 {
public:
    // XP2 declaration 0x2729790
    ~Status1();
    // XP2 declaration 0x272abb0
    Status1(GameCore::Emergency::Reflection::Status1 &&);
    // XP2 declaration 0x272b710
    Status1(const GameCore::Emergency::Reflection::Status1 &);
    // XP2 declaration 0x272f0e0
    Status1();
    // XP2 declaration 0x2786150
    GameCore::Emergency::Reflection::Status1 & operator=(const GameCore::Emergency::Reflection::Status1 &);
private:
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_bGoalCompleted;  // 0x0
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_iPlayerScores;  // 0x18
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_iPlayerTiers;  // 0x30
    bool m_bSuccess;  // 0x48
    int turnsleft;  // 0x4c
};

} // namespace xp2::GameCore::Emergency::Reflection

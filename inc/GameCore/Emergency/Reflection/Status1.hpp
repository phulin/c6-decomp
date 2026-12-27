#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Emergency::Reflection {

struct Status1 {
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_bGoalCompleted;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_iPlayerScores;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_iPlayerTiers;
    bool m_bSuccess;
    int turnsleft;
    Status1() = default;
    Status1(const Status1&) = default;
    Status1(Status1&&) = default;
    Status1& operator=(const Status1&);
    Status1& operator=(Status1&&) = default;
};

} // namespace GameCore::Emergency::Reflection

namespace GameCore::Emergency::Reflection {

// Linux XP2 RVA 0x2786150
[[gnu::used]] inline Status1& Status1::operator=(const Status1&) = default;

} // namespace GameCore::Emergency::Reflection

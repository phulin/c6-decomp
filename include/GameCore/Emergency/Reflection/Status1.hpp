#pragma once

#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Emergency::Reflection {

class Status1 {
public:
    template<class T>
    using Vector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

    // Linux XP2 RVA 0x2729790
    ~Status1() = default;
    // Linux XP2 RVA 0x272abb0
    Status1(GameCore::Emergency::Reflection::Status1 &&) noexcept = default;
    // Linux XP2 RVA 0x272b710
    Status1(const GameCore::Emergency::Reflection::Status1 &) = default;
    // Linux XP2 RVA 0x272f0e0
    Status1() = default;
    // Linux XP2 RVA 0x2786150
    GameCore::Emergency::Reflection::Status1 & operator=(const GameCore::Emergency::Reflection::Status1 &) = default;
    GameCore::Emergency::Reflection::Status1 & operator=(GameCore::Emergency::Reflection::Status1 &&) noexcept = default;

    Vector<bool> m_bGoalCompleted{};  // 0x0
    Vector<int> m_iPlayerScores{};  // 0x18
    Vector<int> m_iPlayerTiers{};  // 0x30
    bool m_bSuccess;  // 0x48
    int turnsleft;  // 0x4c
};

static_assert(sizeof(Status1) == 0x50);

} // namespace GameCore::Emergency::Reflection

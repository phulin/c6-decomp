#pragma once

#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Emergency::Reflection {

class DynamicData1 {
public:
    template<class T>
    using Vector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

    // Linux XP2 RVA 0x27297b0
    ~DynamicData1() = default;
    // Linux XP2 RVA 0x272ab30
    DynamicData1(GameCore::Emergency::Reflection::DynamicData1 &&) noexcept = default;
    // Linux XP2 RVA 0x272b690
    DynamicData1(const GameCore::Emergency::Reflection::DynamicData1 &) = default;
    // Linux XP2 RVA 0x272f070
    DynamicData1() = default;
    // Linux XP2 RVA 0x2786100
    GameCore::Emergency::Reflection::DynamicData1 & operator=(const GameCore::Emergency::Reflection::DynamicData1 &) = default;
    GameCore::Emergency::Reflection::DynamicData1 & operator=(GameCore::Emergency::Reflection::DynamicData1 &&) noexcept = default;

    Vector<GameCore::PlayerTypes> m_eMembers{};  // 0x0
    Vector<String::Basic> m_sGoalNames{};  // 0x18
    Vector<String::Basic> m_sTargetGoalNames{};  // 0x30
    Vector<GameCore::PlayerTypes> m_eCaresAbout{};  // 0x48
    bool m_bStarted;  // 0x60
};

static_assert(sizeof(DynamicData1) == 0x68);

} // namespace GameCore::Emergency::Reflection

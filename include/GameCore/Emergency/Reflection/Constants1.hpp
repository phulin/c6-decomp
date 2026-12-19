#pragma once

#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Emergency::Reflection {

class Constants1 {
public:
    template<class T>
    using Vector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

    // Linux XP2 RVA 0x27297e0
    ~Constants1() = default;
    // Linux XP2 RVA 0x272a820
    Constants1(GameCore::Emergency::Reflection::Constants1 &&) noexcept = default;
    // Linux XP2 RVA 0x272b380
    Constants1(const GameCore::Emergency::Reflection::Constants1 &) = default;
    // Linux XP2 RVA 0x272ede0
    Constants1() = default;
    // Linux XP2 RVA 0x2785f90
    GameCore::Emergency::Reflection::Constants1 & operator=(const GameCore::Emergency::Reflection::Constants1 &) = default;
    GameCore::Emergency::Reflection::Constants1 & operator=(GameCore::Emergency::Reflection::Constants1 &&) noexcept = default;

    GameCore::PlayerTypes m_eTarget;  // 0x0
    GameCore::EmergencyTypes m_eEmergency;  // 0x4
    Vector<String::Basic> m_sMemberRewardText{};  // 0x8
    Vector<String::Basic> m_sMemberRewardTextFirst{};  // 0x20
    Vector<String::Basic> m_sMemberRewardTextTop{};  // 0x38
    Vector<String::Basic> m_sMemberRewardTextBottom{};  // 0x50
    Vector<String::Basic> m_sMemberRewardTextExtra{};  // 0x68
    Vector<String::Basic> m_sTargetRewardText{};  // 0x80
    String::Basic m_sExtraRewards{};  // 0x98
    Vector<String::Basic> m_sBuffText{};  // 0xa0
    String::Basic m_sExtraBuffs{};  // 0xb8
    String::Basic m_sCrisisName{};  // 0xc0
    String::Basic m_sFlavor{};  // 0xc8
    String::Basic m_sTypeDescriptionTentative{};  // 0xd0
    String::Basic m_sTypeDescription{};  // 0xd8
    String::Basic m_sTypeDescriptionShort{};  // 0xe0
    String::Basic m_sGoalDescription{};  // 0xe8
    String::Basic m_sShortGoalDescription{};  // 0xf0
    String::Basic m_sTargetShortGoalDescription{};  // 0xf8
    String::Basic m_sCityName{};  // 0x100
    Vector<String::Basic> m_sScoreSourcesText{};  // 0x108
};

static_assert(sizeof(Constants1) == 0x120);

} // namespace GameCore::Emergency::Reflection

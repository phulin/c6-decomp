#pragma once

#include "XP2/Types.hpp"

namespace GameCore::GameGreatPeople::Reflection {

class TimelineEntry1 {
public:
    // Linux XP2 RVA 0x27581e0
    TimelineEntry1() = default;
    // Linux XP2 RVA 0x27582b0
    ~TimelineEntry1() = default;
    // XP2 declaration 0x27583f0
    bool operator!=(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 & rhs) const;
    // XP2 declaration 0x27585a0
    bool operator==(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 & rhs) const;
    // Linux XP2 RVA 0x2758650
    TimelineEntry1(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 &) = default;
    // Linux XP2 RVA 0x2758820
    TimelineEntry1(GameCore::GameGreatPeople::Reflection::TimelineEntry1 &&) noexcept = default;
    // Linux XP2 RVA 0x27588f0
    GameCore::GameGreatPeople::Reflection::TimelineEntry1 & operator=(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 &) = default;
    // Linux XP2 RVA 0x2758aa0
    GameCore::GameGreatPeople::Reflection::TimelineEntry1 & operator=(GameCore::GameGreatPeople::Reflection::TimelineEntry1 &&) noexcept = default;

    GameCore::GreatPersonIndividualTypes m_eIndividual;  // 0x0
    GameCore::GreatPersonClassTypes m_eClass;  // 0x4
    GameCore::EraTypes m_eEra;  // 0x8
    int m_iCost;  // 0xc
    GameCore::PlayerTypes m_eClaimant;  // 0x10
    int m_iTurnGranted;  // 0x14
    String::Basic m_sActionNameText{};  // 0x18
    String::Basic m_sActionUsageText{};  // 0x20
    String::Basic m_sActionEffectText{};  // 0x28
    String::Basic m_sPassiveNameText{};  // 0x30
    String::Basic m_sPassiveEffectText{};  // 0x38
};

static_assert(sizeof(TimelineEntry1) == 0x40);

} // namespace GameCore::GameGreatPeople::Reflection

#pragma once

#if 0 // XP2 scaffold
// GameCore::GameGreatPeople::Reflection::TimelineEntry1
namespace GameCore::GameGreatPeople::Reflection {
struct TimelineEntry1 {
public:
    // XP2 declaration 0x27581e0
    TimelineEntry1();
    // XP2 declaration 0x27582b0
    ~TimelineEntry1();
    // XP2 declaration 0x2758650
    TimelineEntry1(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 &);
    // XP2 declaration 0x2758820
    TimelineEntry1(GameCore::GameGreatPeople::Reflection::TimelineEntry1 &&);
    // XP2 declaration 0x27588f0
    GameCore::GameGreatPeople::Reflection::TimelineEntry1 & operator=(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 &);
    // XP2 declaration 0x2758aa0
    GameCore::GameGreatPeople::Reflection::TimelineEntry1 & operator=(GameCore::GameGreatPeople::Reflection::TimelineEntry1 &&);
    GameCore::GreatPersonIndividualTypes m_eIndividual;  // offset 0x0
    GameCore::GreatPersonClassTypes m_eClass;  // offset 0x4
    GameCore::EraTypes m_eEra;  // offset 0x8
    int m_iCost;  // offset 0xc
    GameCore::PlayerTypes m_eClaimant;  // offset 0x10
    int m_iTurnGranted;  // offset 0x14
    String::Basic m_sActionNameText;  // offset 0x18
    String::Basic m_sActionUsageText;  // offset 0x20
    String::Basic m_sActionEffectText;  // offset 0x28
    String::Basic m_sPassiveNameText;  // offset 0x30
    String::Basic m_sPassiveEffectText;  // offset 0x38
    // XP2 declaration 0x27585a0
    bool operator==(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 & rhs) const;
    // XP2 declaration 0x27583f0
    bool operator!=(const GameCore::GameGreatPeople::Reflection::TimelineEntry1 & rhs) const;
};
}
#endif // XP2 scaffold

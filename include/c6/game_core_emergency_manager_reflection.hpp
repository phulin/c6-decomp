#pragma once

#if 0 // XP2 scaffold
// GameCore::Emergency::Reflection::Constants1
namespace GameCore::Emergency::Reflection {
struct Constants1 {
public:
    // XP2 declaration 0x27297e0
    ~Constants1();
    // XP2 declaration 0x272a820
    Constants1(GameCore::Emergency::Reflection::Constants1 &&);
    // XP2 declaration 0x272b380
    Constants1(const GameCore::Emergency::Reflection::Constants1 &);
    // XP2 declaration 0x272ede0
    Constants1();
    // XP2 declaration 0x2785f90
    GameCore::Emergency::Reflection::Constants1 & operator=(const GameCore::Emergency::Reflection::Constants1 &);
    GameCore::PlayerTypes m_eTarget;  // offset 0x0
    GameCore::EmergencyTypes m_eEmergency;  // offset 0x4
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > m_sMemberRewardText;  // offset 0x8
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > m_sMemberRewardTextFirst;  // offset 0x20
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > m_sMemberRewardTextTop;  // offset 0x38
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > m_sMemberRewardTextBottom;  // offset 0x50
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > m_sMemberRewardTextExtra;  // offset 0x68
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > m_sTargetRewardText;  // offset 0x80
    String::Basic m_sExtraRewards;  // offset 0x98
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > m_sBuffText;  // offset 0xa0
    String::Basic m_sExtraBuffs;  // offset 0xb8
    String::Basic m_sCrisisName;  // offset 0xc0
    String::Basic m_sFlavor;  // offset 0xc8
    String::Basic m_sTypeDescriptionTentative;  // offset 0xd0
    String::Basic m_sTypeDescription;  // offset 0xd8
    String::Basic m_sTypeDescriptionShort;  // offset 0xe0
    String::Basic m_sGoalDescription;  // offset 0xe8
    String::Basic m_sShortGoalDescription;  // offset 0xf0
    String::Basic m_sTargetShortGoalDescription;  // offset 0xf8
    String::Basic m_sCityName;  // offset 0x100
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > m_sScoreSourcesText;  // offset 0x108
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Emergency::Reflection::DynamicData1
namespace GameCore::Emergency::Reflection {
struct DynamicData1 {
public:
    // XP2 declaration 0x27297b0
    ~DynamicData1();
    // XP2 declaration 0x272ab30
    DynamicData1(GameCore::Emergency::Reflection::DynamicData1 &&);
    // XP2 declaration 0x272b690
    DynamicData1(const GameCore::Emergency::Reflection::DynamicData1 &);
    // XP2 declaration 0x272f070
    DynamicData1();
    // XP2 declaration 0x2786100
    GameCore::Emergency::Reflection::DynamicData1 & operator=(const GameCore::Emergency::Reflection::DynamicData1 &);
    Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > m_eMembers;  // offset 0x0
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > m_sGoalNames;  // offset 0x18
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > m_sTargetGoalNames;  // offset 0x30
    Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > m_eCaresAbout;  // offset 0x48
    bool m_bStarted;  // offset 0x60
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Emergency::Reflection::Status1
namespace GameCore::Emergency::Reflection {
struct Status1 {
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
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_bGoalCompleted;  // offset 0x0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_iPlayerScores;  // offset 0x18
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_iPlayerTiers;  // offset 0x30
    bool m_bSuccess;  // offset 0x48
    int turnsleft;  // offset 0x4c
};
}
#endif // XP2 scaffold

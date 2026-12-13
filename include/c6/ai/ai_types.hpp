#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::SettleScoreInformation
namespace GameCore::AI {
struct SettleScoreInformation {
public:
    // XP2 declaration 0x2128200
    SettleScoreInformation();
    // XP2 declaration 0x21282c0
    ~SettleScoreInformation();
    // XP2 declaration 0x2132510
    SettleScoreInformation(const GameCore::AI::SettleScoreInformation &);
    // XP2 declaration 0x2132610
    SettleScoreInformation(GameCore::AI::SettleScoreInformation &&);
    int PlotIndex;  // offset 0x0
    GameCore::FixedPoint Score;  // offset 0x4
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > IsGoodReason;  // offset 0x8
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > Title;  // offset 0x20
    Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > Explanation;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TriggeredTreeInfo
namespace GameCore::AI {
struct TriggeredTreeInfo {
public:
    // XP2 declaration 0x2103710
    ~TriggeredTreeInfo();
    // XP2 declaration 0x2112060
    GameCore::AI::TriggeredTreeInfo & operator=(const GameCore::AI::TriggeredTreeInfo &);
    // XP2 declaration 0x26e8bd0
    TriggeredTreeInfo(const GameCore::AI::TriggeredTreeInfo &);
    // XP2 declaration 0x26e8c90
    TriggeredTreeInfo(GameCore::AI::TriggeredTreeInfo &&);
    String::Basic TreeName;  // offset 0x0
    String::Basic OpName;  // offset 0x8
    int Priority;  // offset 0x10
    // XP2 declaration 0x21036b0
    TriggeredTreeInfo();
};
}
#endif // XP2 scaffold

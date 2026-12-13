#pragma once

#if 0 // XP2 scaffold
// GameCore::AiGrandStrategic::Reflection::Variants1
namespace GameCore::AiGrandStrategic::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x2706640
    Variants1();
    // XP2 declaration 0x2706750
    ~Variants1();
    // XP2 declaration 0x2706790
    GameCore::AiGrandStrategic::Reflection::Variants1 & operator=(const GameCore::AiGrandStrategic::Reflection::Variants1 &);
    // XP2 declaration 0x27c7780
    Variants1(GameCore::AiGrandStrategic::Reflection::Variants1 &&);
    // XP2 declaration 0x27c8240
    Variants1(const GameCore::AiGrandStrategic::Reflection::Variants1 &);
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > BestSettlingSpots;  // offset 0x0
    Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> > BestSettlingScores;  // offset 0x18
    Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > BestTechsToResearch;  // offset 0x30
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > BestTechScores;  // offset 0x48
    Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > BestCivicsToResearch;  // offset 0x60
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > BestCivicsScores;  // offset 0x78
};
}
#endif // XP2 scaffold

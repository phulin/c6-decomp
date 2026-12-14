#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AiGrandStrategic::Reflection {

class Variants1 {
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
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> BestSettlingSpots;  // 0x0
    xp2::Type<"Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> >"> BestSettlingScores;  // 0x18
    xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> BestTechsToResearch;  // 0x30
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> BestTechScores;  // 0x48
    xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> BestCivicsToResearch;  // 0x60
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> BestCivicsScores;  // 0x78
};

} // namespace xp2::GameCore::AiGrandStrategic::Reflection

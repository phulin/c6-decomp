#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"

namespace GameCore::AiGrandStrategic::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x2706640 0x2706750 0x2706790 0x27c7780 0x27c8240
class Variants1 {
public:
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> BestSettlingSpots;  // 0x0
    ::Types::Vector<GameCore::AI::SettleScoreInformation, ::Types::LinearAlloc::Default<1, 0>> BestSettlingScores;  // 0x18
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> BestTechsToResearch;  // 0x30
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> BestTechScores;  // 0x48
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> BestCivicsToResearch;  // 0x60
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> BestCivicsScores;  // 0x78
};

} // namespace GameCore::AiGrandStrategic::Reflection

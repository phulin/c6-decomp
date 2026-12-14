#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include <vector>

namespace GameCore::AiGrandStrategic::Reflection {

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
    std::vector<int> BestSettlingSpots;  // 0x0
    std::vector<GameCore::AI::SettleScoreInformation> BestSettlingScores;  // 0x18
    std::vector<unsigned int> BestTechsToResearch;  // 0x30
    std::vector<int> BestTechScores;  // 0x48
    std::vector<unsigned int> BestCivicsToResearch;  // 0x60
    std::vector<int> BestCivicsScores;  // 0x78
};

} // namespace GameCore::AiGrandStrategic::Reflection

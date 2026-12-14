#pragma once

#include "xp2/types.hpp"
#include <vector>

namespace GameCore::AiCityBuild::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x2705ea0
    Variants1();
    // XP2 declaration 0x2705f70
    ~Variants1();
    // XP2 declaration 0x2705fc0
    GameCore::AiCityBuild::Reflection::Variants1 & operator=(const GameCore::AiCityBuild::Reflection::Variants1 &);
    // XP2 declaration 0x27c7350
    Variants1(GameCore::AiCityBuild::Reflection::Variants1 &&);
    // XP2 declaration 0x27c8410
    Variants1(const GameCore::AiCityBuild::Reflection::Variants1 &);
private:
    unsigned int CityID;  // 0x0
    std::vector<unsigned int> BuildUnitHashes;  // 0x8
    std::vector<int> BuilderStartingIndices;  // 0x20
    std::vector<int> BestImprovementSpots;  // 0x38
    std::vector<unsigned int> BestImprovementHashes;  // 0x50
    std::vector<int> BestImprovementScores;  // 0x68
    std::vector<unsigned int> BuildRecommendationHashes;  // 0x80
    std::vector<int> BuildRecommendationScores;  // 0x98
};

} // namespace GameCore::AiCityBuild::Reflection

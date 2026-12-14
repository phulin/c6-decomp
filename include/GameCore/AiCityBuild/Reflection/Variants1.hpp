#pragma once

#include "xp2/types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AiCityBuild::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x2705ea0 0x2705f70 0x2705fc0 0x27c7350 0x27c8410
class Variants1 {
public:
    unsigned int CityID;  // 0x0
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> BuildUnitHashes;  // 0x8
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> BuilderStartingIndices;  // 0x20
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> BestImprovementSpots;  // 0x38
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> BestImprovementHashes;  // 0x50
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> BestImprovementScores;  // 0x68
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> BuildRecommendationHashes;  // 0x80
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> BuildRecommendationScores;  // 0x98
};

} // namespace GameCore::AiCityBuild::Reflection

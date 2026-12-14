#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AiCityBuild::Reflection {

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
    xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> BuildUnitHashes;  // 0x8
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> BuilderStartingIndices;  // 0x20
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> BestImprovementSpots;  // 0x38
    xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> BestImprovementHashes;  // 0x50
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> BestImprovementScores;  // 0x68
    xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> BuildRecommendationHashes;  // 0x80
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> BuildRecommendationScores;  // 0x98
};

} // namespace xp2::GameCore::AiCityBuild::Reflection

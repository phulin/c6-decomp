#pragma once

#if 0 // XP2 scaffold
// GameCore::AiCityBuild::Reflection::Variants1
namespace GameCore::AiCityBuild::Reflection {
struct Variants1 {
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
    uint CityID;  // offset 0x0
    Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > BuildUnitHashes;  // offset 0x8
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > BuilderStartingIndices;  // offset 0x20
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > BestImprovementSpots;  // offset 0x38
    Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > BestImprovementHashes;  // offset 0x50
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > BestImprovementScores;  // offset 0x68
    Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > BuildRecommendationHashes;  // offset 0x80
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > BuildRecommendationScores;  // offset 0x98
};
}
#endif // XP2 scaffold

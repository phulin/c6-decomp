#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::Region::AreaContinentPair
namespace GameCore::Map::Region {
struct AreaContinentPair {
public:
    // XP2 declaration 0x2d09710
    AreaContinentPair();
    // XP2 declaration 0x2d097a0
    AreaContinentPair(GameCore::Map::Region::AreaContinentPair &&);
    GameCore::IDType iArea;  // offset 0x0
    GameCore::ContinentTypes eContinent;  // offset 0x4
    HEXVec_i hiCentroid;  // offset 0x8
    uint nPlots;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Region::ContinentMarking
namespace GameCore::Map::Region {
struct ContinentMarking {
public:
    // XP2 declaration 0x2d08ff0
    ContinentMarking(GameCore::Map::Region::ContinentMarking &&);
    GameCore::PlotCoord Centroid;  // offset 0x0
    int NumPlots;  // offset 0x8
    GameCore::ContinentTypes ContinentType;  // offset 0xc
    // XP2 declaration 0x2d08f50
    ContinentMarking();
};
}
#endif // XP2 scaffold

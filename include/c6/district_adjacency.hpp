#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::Improvement::Yields::YieldContributions
namespace GameCore::Map::Improvement {
struct Yields::YieldContributions {
public:
    // XP2 declaration 0x2a412e0
    YieldContributions();
    // XP2 declaration 0x2a412f0
    ~YieldContributions();
    // XP2 declaration 0x2a41530
    YieldContributions(GameCore::Map::Improvement::Yields::YieldContributions &&);
    uint uiAdjacencyYieldChangeType;  // offset 0x0
    GameCore::Map::Improvement::Yields::PlotIndexArray kPlots;  // offset 0x8
};
}
#endif // XP2 scaffold

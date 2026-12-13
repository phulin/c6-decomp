#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AiMapChange
namespace GameCore::AI {
struct AiMapChange {
public:
    // XP2 declaration 0x21d6b90
    AiMapChange(GameCore::AI::AiMapChange &&);
    GameCore::PlotCoord Location;  // offset 0x0
    int PlotIndex;  // offset 0x8
    GameCore::BuildingTypes AddedWonder;  // offset 0xc
    GameCore::DistrictTypes AddedDistrict;  // offset 0x10
    GameCore::ImprovementTypes AddedImprovement;  // offset 0x14
    // XP2 declaration 0x21d6af0
    AiMapChange();
};
}
#endif // XP2 scaffold

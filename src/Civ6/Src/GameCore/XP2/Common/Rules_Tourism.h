#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Requirements { struct Results; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Rules {

class Tourism {
public:
    // XP2 declaration 0x2bf2450
    static bool CanEverTourismBomb(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2bf24c0
    static bool CanTourismBomb(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Unit::Instance * pkUnit, GameCore::Requirements::Results & res);
    // XP2 declaration 0x2bf2910
    static int GetTourismBombValue(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2bf28a0
    static int GetTourismBombValueBuilding(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2bf2900
    static int GetTourismBombValueWonders();
    // XP2 declaration 0x2bf2b90
    static void ResolveAdditionalTourismBombEffects(GameCore::RockBandResultTypes eResult, GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation, int iTourism);
    // XP2 declaration 0x2bf3690
    static GameCore::RockBandResultTypes GetConcertResult(GameCore::Unit::Instance * pkBand);
    // XP2 declaration 0x2bf38d0
    static int GetProbabilityUnitDies(const GameCore::Unit::Instance * pkBand, const GameCore::PlotCoord & kLocation);
private:
    // XP2 declaration 0x2bf37a0
    static eastl::vector<int, eastl::allocator> GetResultsArray(const GameCore::Unit::Instance * pkBand, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bf3a30
    static int ComputeDieRollModifier(const GameCore::Unit::Instance * pkBand, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bf3a70
    static int GetNumRollsForResult(int iLowRoll, int iHighRoll);
    // XP2 declaration 0x2bf3aa0
    static int CalculateLevel(const GameCore::Unit::Instance * pkBand, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bf3670
    static int CalculateTourismBonusYield(int iTourism, int iModifier);
    // XP2 declaration 0x2bf3600
    static void LevelUpRockBand(GameCore::Unit::Instance * pkRockBand);
};

} // namespace GameCore::Rules

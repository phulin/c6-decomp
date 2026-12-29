#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Unit::Sight {

class PlotEntry {
public:
    uint m_uiIndex;
    int m_iRing;
    // XP2 declaration 0x2c38670
    PlotEntry();
    // XP2 declaration 0x2c482c0
    PlotEntry(uint uiIndex, int iRing);
    // XP2 declaration 0x2c45990
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit::Sight

namespace GameCore::Unit::Sight { class PlotEntry; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Unit::Sight {

using PlotArray = ::Types::Vector<GameCore::Unit::Sight::PlotEntry, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Unit::Sight

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Sight {

class Manager {
public:
    // XP2 declaration 0x2c45a30
    static void UpdateMap(GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kLoc, bool bAddToMap);
    // XP2 declaration 0x2c46bb0
    static int GetSightDistanceModifier(GameCore::PlayerTypes ePlayer, int iPlotX, int iPlotY);
    // XP2 declaration 0x2c46c40
    static int GetSightThroughDistanceModifer(int iPlotX, int iPlotY, bool bIncludeFeatures, bool bIncludeTerrain);
    // XP2 declaration 0x2c45f70
    static void GetSightPlots(GameCore::PlayerTypes ePlayer, int iRange, int iCenterX, int iCenterY, bool bSeeThroughFeatures, bool bSeeThroughTerrain, GameCore::Unit::Sight::PlotArray & aPlotArray);
    // XP2 declaration 0x2c47940
    static bool CanSeePlot(const GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer, int iRange, const GameCore::PlotCoord & origin, const GameCore::PlotCoord & destination);
    // XP2 declaration 0x2c46af0
    static void PolulateSight(GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kLoc);
    // XP2 declaration 0x2c459f0
    static uint GetSightPlotBufferSize(int iSightRange);
private:
    // XP2 declaration 0x2c47a60
    static bool CanSeeDisplacedPlot(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * origin, const GameCore::Map::Plot::Instance * destination, int dX, int dY, bool firstPlot, bool outerRing);
    // XP2 declaration 0x2c46cf0
    static bool IsInSightPlots(GameCore::PlayerTypes ePlayer, int iRange, int iCenterX, int iCenterY, bool bSeeThroughFeatures, int iTargetPlot);
    // XP2 declaration 0x2c45c40
    static void DoUpdateMap(GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kLoc, const GameCore::Unit::Sight::PlotArray & kSightPlotsArray, bool bAddToMap);
};

inline PlotEntry::PlotEntry(uint uiIndex, int iRing) : m_uiIndex(uiIndex), m_iRing(iRing) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Unit::Sight {
inline PlotEntry::PlotEntry() = default;
}

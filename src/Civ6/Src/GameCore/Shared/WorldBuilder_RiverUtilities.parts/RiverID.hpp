#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Rivers { struct RiverLocation; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::WorldBuilder::Rivers {

class RiverID {
    static const int INVALID = -1;
    int m_iIndex;
public:
    // XP2 declaration 0x2d723a0
    RiverID();
    // XP2 declaration 0x2d72540
    RiverID(int iPlotID, GameCore::DirectionTypes eEdge);
    // XP2 declaration 0x2d72310
    RiverID(const GameCore::WorldBuilder::Rivers::RiverLocation & rLocation);
    // XP2 declaration 0x2d723b0
    bool Valid() const;
    bool operator==(const GameCore::WorldBuilder::Rivers::RiverID &) const;
    bool operator!=(const GameCore::WorldBuilder::Rivers::RiverID &) const;
    // XP2 declaration 0x2d725c0
    int GetIndex() const;
    // XP2 declaration 0x2d725d0
    int GetPlotID() const;
    // XP2 declaration 0x2d72600
    GameCore::DirectionTypes GetEdge() const;
private:
    // XP2 declaration 0x2d72580
    static int GetIndex(int iPlotID, GameCore::DirectionTypes eEdge);
    // XP2 declaration 0x2d725b0
    RiverID(int iIndex);
};

} // namespace GameCore::WorldBuilder::Rivers

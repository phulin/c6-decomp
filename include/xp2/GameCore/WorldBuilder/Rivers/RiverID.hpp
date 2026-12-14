#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Rivers {

class RiverID {
public:
    // XP2 declaration 0x2d72310
    RiverID(const GameCore::WorldBuilder::Rivers::RiverLocation & rLocation);
    // XP2 declaration 0x2d723a0
    RiverID();
    // XP2 declaration 0x2d723b0
    bool Valid() const;
    // XP2 declaration 0x2d72540
    RiverID(int iPlotID, GameCore::DirectionTypes eEdge);
private:
    // XP2 declaration 0x2d72580
    static int GetIndex(int iPlotID, GameCore::DirectionTypes eEdge);
    // XP2 declaration 0x2d725b0
    RiverID(int iIndex);
public:
    // XP2 declaration 0x2d725c0
    int GetIndex() const;
    // XP2 declaration 0x2d725d0
    int GetPlotID() const;
    // XP2 declaration 0x2d72600
    GameCore::DirectionTypes GetEdge() const;
private:
    xp2::Type<"const int"> INVALID;
    int m_iIndex;  // 0x0
};

} // namespace xp2::GameCore::WorldBuilder::Rivers

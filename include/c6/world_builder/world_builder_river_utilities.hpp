#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Rivers::RiverExitEntry
namespace GameCore::WorldBuilder::Rivers {
struct RiverExitEntry {
public:
    int riverID;  // offset 0x0
    GameCore::WorldBuilder::Rivers::RiverLocation kLocation;  // offset 0x4
    // No separate body
    RiverExitEntry();
    // XP2 declaration 0x2d72480
    RiverExitEntry(int theRiverID, GameCore::WorldBuilder::Rivers::RiverLocation theLocation);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Rivers::RiverID
namespace GameCore::WorldBuilder::Rivers {
class RiverID {
public:
    // XP2 declaration 0x2d723a0
    RiverID();
    // XP2 declaration 0x2d72540
    RiverID(int iPlotID, GameCore::DirectionTypes eEdge);
    // XP2 declaration 0x2d72310
    RiverID(const GameCore::WorldBuilder::Rivers::RiverLocation & rLocation);
    // XP2 declaration 0x2d723b0
    bool Valid() const;
    // No separate body
    bool operator==(const GameCore::WorldBuilder::Rivers::RiverID &) const;
    // No separate body
    bool operator!=(const GameCore::WorldBuilder::Rivers::RiverID &) const;
    // XP2 declaration 0x2d725c0
    int GetIndex() const;
    // XP2 declaration 0x2d725d0
    int GetPlotID() const;
    // XP2 declaration 0x2d72600
    GameCore::DirectionTypes GetEdge() const;
private:
    static const int INVALID = -1;
    // XP2 declaration 0x2d72580
    static int GetIndex(int iPlotID, GameCore::DirectionTypes eEdge);
    // XP2 declaration 0x2d725b0
    RiverID(int iIndex);
    int m_iIndex;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Rivers::RiverLocation
namespace GameCore::WorldBuilder::Rivers {
struct RiverLocation {
public:
    // No separate body
    RiverLocation();
    // XP2 declaration 0x2d723c0
    RiverLocation(GameCore::WorldBuilder::Rivers::RiverID riverID);
    // XP2 declaration 0x2d72440
    RiverLocation(int iPlot, GameCore::DirectionTypes eEdge);
    int m_iPlotID;  // offset 0x0
    GameCore::DirectionTypes m_eEdge;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Rivers::RiverVisitedFlags
namespace GameCore::WorldBuilder::Rivers {
class RiverVisitedFlags {
public:
    // XP2 declaration 0x2d72400
    RiverVisitedFlags();
    // XP2 declaration 0x2d72450
    ~RiverVisitedFlags();
    // XP2 declaration 0x2d72410
    void SetSize(uint uiPlotCount);
    // XP2 declaration 0x2d72560
    void ClearAllFlags();
    // XP2 declaration 0x2d72370
    void SetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID);
    // No separate body
    void ClearVisited(GameCore::WorldBuilder::Rivers::RiverID);
    // XP2 declaration 0x2d72330
    bool GetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID) const;
private:
    std::__1::vector<unsigned char, std::__1::allocator<unsigned char> > m_Storage;  // offset 0x0
};
}
#endif // XP2 scaffold

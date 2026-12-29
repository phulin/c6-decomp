#include <memory>
#include <vector>
#include <EASTL/vector.h>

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

namespace GameCore::WorldBuilder::Rivers { class RiverID; }

namespace GameCore::WorldBuilder::Rivers {

struct RiverLocation {
    int m_iPlotID;
    GameCore::DirectionTypes m_eEdge;
    RiverLocation();
    // XP2 declaration 0x2d723c0
    RiverLocation(GameCore::WorldBuilder::Rivers::RiverID riverID);
    // XP2 declaration 0x2d72440
    RiverLocation(int iPlot, GameCore::DirectionTypes eEdge);
};

} // namespace GameCore::WorldBuilder::Rivers

namespace GameCore::WorldBuilder::Rivers { class RiverID; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::WorldBuilder::Rivers {

class RiverVisitedFlags {
    std::vector<unsigned char, std::allocator<unsigned char> > m_Storage;
public:
    // XP2 declaration 0x2d72410
    void SetSize(uint uiPlotCount);
    // XP2 declaration 0x2d72560
    void ClearAllFlags();
    // XP2 declaration 0x2d72370
    void SetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID);
    void ClearVisited(GameCore::WorldBuilder::Rivers::RiverID);
    // XP2 declaration 0x2d72330
    bool GetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID) const;
};

using RiverManagerIDs = eastl::vector<int, eastl::allocator>;

struct RiverExitEntry {
    int riverID;
    GameCore::WorldBuilder::Rivers::RiverLocation kLocation;
    RiverExitEntry();
    // XP2 declaration 0x2d72480
    RiverExitEntry(int theRiverID, GameCore::WorldBuilder::Rivers::RiverLocation theLocation);
};

} // namespace GameCore::WorldBuilder::Rivers

namespace GameCore::WorldBuilder::Rivers { struct RiverExitEntry; }

namespace GameCore::WorldBuilder::Rivers {

using RiverExitEntryVector = eastl::vector<GameCore::WorldBuilder::Rivers::RiverExitEntry, eastl::allocator>;

} // namespace GameCore::WorldBuilder::Rivers

namespace GameCore::Map { class Instance; }
namespace GameCore::WorldBuilder::Rivers { class RiverID; }
namespace GameCore::WorldBuilder::Rivers { struct RiverLocation; }
namespace GameCore::WorldBuilder::Rivers { class RiverVisitedFlags; }

namespace GameCore::WorldBuilder::Rivers {

// XP2 declaration 0x2d71780
bool AllRiversHaveMouths(const GameCore::Map::Instance & rMap);
// XP2 declaration 0x2d71210
void FindDownstreamPlots(const GameCore::WorldBuilder::Rivers::RiverLocation & rRiver, GameCore::Map::Instance & rMap, GameCore::WorldBuilder::Rivers::RiverVisitedFlags & kFlowUpdatedFlags, GameCore::WorldBuilder::Rivers::RiverExitEntryVector & kRiverExits);
// XP2 declaration 0x2d70e30
GameCore::WorldBuilder::Rivers::RiverID FindMouth(const GameCore::WorldBuilder::Rivers::RiverLocation & rRiver, const GameCore::Map::Instance & rMap, GameCore::WorldBuilder::Rivers::RiverVisitedFlags & rVisitedFlags, GameCore::WorldBuilder::Rivers::RiverManagerIDs * pkRiverManagerIDs);
// XP2 declaration 0x2d70ca0
void FindMouth(const GameCore::WorldBuilder::Rivers::RiverLocation & rRiver, const GameCore::Map::Instance & rMap, GameCore::WorldBuilder::Rivers::RiverID & rMouthOut, GameCore::WorldBuilder::Rivers::RiverVisitedFlags & rVisitedFlags, GameCore::WorldBuilder::Rivers::RiverManagerIDs * pkRiverManagerIDs);
// XP2 declaration 0x2d71050
void FixupRiverFlow(const GameCore::WorldBuilder::Rivers::RiverLocation & rRiver, GameCore::Map::Instance & rMap, GameCore::WorldBuilder::Rivers::RiverVisitedFlags & rVisitedFlags, GameCore::WorldBuilder::Rivers::RiverVisitedFlags & kFlowUpdatedFlags);
// XP2 declaration 0x2d710f0
void FixupRiverFlow(GameCore::Map::Instance & rMap);
// XP2 declaration 0x2d71380
void FixupRiverPlotOrdering(const GameCore::WorldBuilder::Rivers::RiverLocation & rRiver, GameCore::Map::Instance & rMap, GameCore::WorldBuilder::Rivers::RiverVisitedFlags & rVisitedFlags, GameCore::WorldBuilder::Rivers::RiverVisitedFlags & kUpdatedFlags);
// XP2 declaration 0x2d715f0
void FixupRiverPlotOrdering(GameCore::Map::Instance & rMap);
// XP2 declaration 0x2d70e80
GameCore::FlowDirectionTypes GetMouthRiverFlow(const GameCore::WorldBuilder::Rivers::RiverLocation & rMouth, const GameCore::Map::Instance & rMap);
// XP2 declaration 0x2d70c50
bool IsRiver(const GameCore::WorldBuilder::Rivers::RiverLocation & rRiver, const GameCore::Map::Instance & rMap);
// XP2 declaration 0x2d71710
bool RiverHasMouth(const GameCore::WorldBuilder::Rivers::RiverLocation & rRiver, const GameCore::Map::Instance & rMap, GameCore::WorldBuilder::Rivers::RiverVisitedFlags & rVisitedFlags);
// XP2 declaration 0x2d70f40
void SetFlow(const GameCore::WorldBuilder::Rivers::RiverLocation & rRiver, GameCore::FlowDirectionTypes eDir, GameCore::Map::Instance & rMap, GameCore::WorldBuilder::Rivers::RiverVisitedFlags & kFlowUpdatedFlags);
// XP2 declaration 0x2d71890
bool SplitsRiverFromMouth(const GameCore::Map::Instance & rMap, int iPlotID, GameCore::DirectionTypes eEdge);

} // namespace GameCore::WorldBuilder::Rivers

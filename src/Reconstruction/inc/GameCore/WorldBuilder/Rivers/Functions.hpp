#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class Instance; }
namespace GameCore::WorldBuilder::Rivers { class RiverID; }
namespace GameCore::WorldBuilder::Rivers { struct RiverLocation; }
namespace GameCore::WorldBuilder::Rivers { class RiverVisitedFlags; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_RiverUtilities.parts/RiverExitEntryVector.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_RiverUtilities.parts/RiverManagerIDs.hpp"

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

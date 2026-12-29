#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Region { class Instance; }
namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

namespace GameCore::Map::Region {

class Builder {
protected:
    bool m_isInitialized;
    GameCore::Map::Region::Instance * m_buildRegion;
    GameCore::Map::Instance * m_map;
    GameCore::Pathfinder::Instance * m_regionFinder;
    GameCore::Map::MapAnalysis m_regionAnalyzer;
public:
    // XP2 declaration 0x2d04550
    Builder(GameCore::Map::Instance * map);
    // XP2 declaration 0x2d04570
    ~Builder();
    // XP2 declaration 0x2d04580
    void Initialize();
    // XP2 declaration 0x2d04ce0
    void Uninitialize();
    // XP2 declaration 0x2d04d20
    void Recalculate();
    // XP2 declaration 0x2d04d80
    void Calculate();
    // XP2 declaration 0x2d050b0
    int BuildContinents(int nDesiredContinents, int nMinContinentSize, const ContinentTypesArray aContinentIDs);
protected:
    // XP2 declaration 0x2d04770
    int RegionValid(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * finder);
    // XP2 declaration 0x2d04c60
    int JoinRegion(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * finder);
    // XP2 declaration 0x2d04730
    int PathDest(int toX, int toY, const void * pointer, GameCore::Pathfinder::Instance * finder);
};

} // namespace GameCore::Map::Region

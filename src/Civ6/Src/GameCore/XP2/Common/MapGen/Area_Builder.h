#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Area { class Instance; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

namespace GameCore::Map::Area {

class Builder {
protected:
    GameCore::Map::Area::Instance * m_pkBuildArea;
    GameCore::Map::Instance * m_pkParent;
    GameCore::Pathfinder::Instance * m_pkAreaFinder;
public:
    // XP2 declaration 0x2cebd40
    Builder(GameCore::Map::Instance * pkParent);
    // XP2 declaration 0x2cebd50
    ~Builder();
    // XP2 declaration 0x2cebd60
    void Initialize();
    // XP2 declaration 0x2cec150
    void Recalculate();
    // XP2 declaration 0x2cec1c0
    void Calculate();
    // XP2 declaration 0x2ceea90
    GameCore::Pathfinder::Instance * GetPathfinder();
protected:
    // XP2 declaration 0x2cebf40
    int AreaValid(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * finder);
    // XP2 declaration 0x2cec000
    int JoinArea(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2cebf00
    int PathDest(int iToX, int iToY, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
};

} // namespace GameCore::Map::Area

namespace GameCore::Map {
inline GameCore::Pathfinder::Instance * Area::Builder::GetPathfinder() {
    return m_pkAreaFinder;
}
}

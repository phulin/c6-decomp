#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Landmass { class Instance; }
namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

namespace GameCore::Map::Landmass {

class Builder {
protected:
    GameCore::Map::Landmass::Instance * m_pkBuildLandmass;
    GameCore::Map::Instance * m_pkParent;
public:
    // XP2 declaration 0x2cee7a0
    Builder(GameCore::Map::Instance * pkParent);
    // XP2 declaration 0x2cee7b0
    void Initialize();
    // XP2 declaration 0x2cee7c0
    void Recalculate();
    // XP2 declaration 0x2cee820
    void Calculate();
protected:
    // XP2 declaration 0x2cee9b0
    int LandmassValid(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2ceea20
    int JoinLandmass(GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
};

} // namespace GameCore::Map::Landmass

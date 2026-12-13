#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::MovementNode
namespace GameCore::Cache::Unit {
struct MovementNode : public GameCore::Pathfinder::ResultNode {
public:
    // XP2 declaration 0x2807d60
    MovementNode(GameCore::Cache::Unit::MovementNode &&);
    short m_iPortalSource;  // offset 0x10
    short m_iPortalDestination;  // offset 0x12
    // XP2 declaration 0x2807cc0
    MovementNode();
    // XP2 declaration 0x2805f10
    void Copy(const GameCore::Pathfinder::ResultNode & kSrc);
    // No separate body
    const GameCore::Cache::Unit::MovementNode * GetTurnDest(int) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::MovementNodeArray
namespace GameCore::Cache::Unit {
class MovementNodeArray : public Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1, 0> > {
public:
    // XP2 declaration 0x27b3a90
    MovementNodeArray();
    // XP2 declaration 0x2805f20
    const GameCore::Cache::Unit::MovementNode * GetTurnDest(int iTurn) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::MovementObstacles
namespace GameCore::Cache::Unit {
struct MovementObstacles {
public:
    // XP2 declaration 0x27b3aa0
    MovementObstacles();
    // XP2 declaration 0x27b3b00
    ~MovementObstacles();
    GameCore::Cache::Unit::PlotList rivers;  // offset 0x0
};
}
#endif // XP2 scaffold

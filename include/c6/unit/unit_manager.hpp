#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::MovementNodeArray
namespace GameCore::Unit {
class MovementNodeArray : public Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1, 0> > {
public:
    // XP2 declaration 0x2ce59b0
    MovementNodeArray();
    // XP2 declaration 0x26aec30
    const GameCore::Unit::MovementNode * GetTurnDest(int iTurn) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::MovementObstacles
namespace GameCore::Unit {
struct MovementObstacles {
public:
    // XP2 declaration 0x2ce59c0
    MovementObstacles();
    // XP2 declaration 0x2ce5a00
    ~MovementObstacles();
    GameCore::Unit::Movement::PlotList rivers;  // offset 0x0
};
}
#endif // XP2 scaffold

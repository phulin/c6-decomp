#pragma once

#include "Libraries.hpp"

#include "GameCore/FixedPoint.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"

namespace GameCore::Formation {

class PathNode : public GameCore::Pathfinder::ResultNode {
public:
    PathNode();
    GameCore::FixedPoint GetMovesRemaining() const;
    // XP2 declaration 0x2da4de0
    int GetTurn() const;
};

} // namespace GameCore::Formation

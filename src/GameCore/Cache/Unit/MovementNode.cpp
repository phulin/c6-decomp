#include "GameCore/Cache/Unit/MovementNode.hpp"
#include "au/GameCore/Cache/Unit/MovementNode.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2805f10
void MovementNode::Copy(const GameCore::Pathfinder::ResultNode & source) {
    GameCore::Pathfinder::ResultNode::operator=(source);
}



} // namespace GameCore::Cache::Unit

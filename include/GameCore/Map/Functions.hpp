#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Map {

// XP2 declaration 0x2a474d0
const GameCore::Map::Instance & GetInstance();
// XP2 declaration 0x2a474f0
const GameCore::Map::IInstance & GetInstance(const GameCore::Interfaces::ICore * pkParent);
// XP2 declaration 0x2a47510
const GameCore::Map::IInstance & Get(const GameCore::Interfaces::ICore * pkParent);
// XP2 declaration 0x2a47530
const GameCore::Map::IInstance & GetInstance(const GameCore::Interfaces::ICore & kParent);
// XP2 declaration 0x2a47550
const GameCore::Map::IInstance & Get(const GameCore::Interfaces::ICore & kParent);
// XP2 declaration 0x2a4f700
void UninitializeUtilities();
} // namespace GameCore::Map

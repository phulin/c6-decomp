#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Capabilities { class Instance; }

#include "uint.hpp"

namespace GameCore::Game::Capabilities {

class InstanceComparator {
public:
    // XP2 declaration 0x29669c0
    bool operator()(const GameCore::Game::Capabilities::Instance & a, const GameCore::Game::Capabilities::Instance & b) const;
    // XP2 declaration 0x29669b0
    bool operator()(const GameCore::Game::Capabilities::Instance & a, const uint & b) const;
};

} // namespace GameCore::Game::Capabilities

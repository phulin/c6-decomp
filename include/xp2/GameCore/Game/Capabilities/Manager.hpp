#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Capabilities {

class Manager {
public:
    // XP2 declaration 0x290deb0
    ~Manager();
    // XP2 declaration 0x29658e0
    static const GameCore::Game::Capabilities::Manager & GetInstance();
    // XP2 declaration 0x29658f0
    static bool HasInstance();
private:
    xp2::Type<"std::__1::vector<GameCore::Game::Capabilities::Instance, std::__1::allocator<GameCore::Game::Capabilities::Instance> >"> m_Capabilities;  // 0x0
    xp2::Type<"GameCore::Game::Capabilities::Manager::SharedPlayerAllowances"> m_kSharedPlayerAllowances;  // 0x18
};

} // namespace xp2::GameCore::Game::Capabilities

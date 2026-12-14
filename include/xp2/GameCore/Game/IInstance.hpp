#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICore.hpp"

namespace xp2::GameCore::Game {

// Native base: public CoreComponentContainer<GameCore::Game::Component::IInstance>
class IInstance : public GameCore::Interfaces::ICore {
public:
    // XP2 declaration 0x29f52a0
    IInstance();
    // XP2 declaration 0x29f52d0
    // XP2 declaration 0x29f52f0
    virtual ~IInstance();
};

} // namespace xp2::GameCore::Game

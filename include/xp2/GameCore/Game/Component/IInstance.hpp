#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Component {

// Native base: public CoreComponent<GameCore::Game::IInstance>
class IInstance {
public:
    // XP2 declaration 0x2976d30
    IInstance();
    // XP2 declaration 0x2976d50
    // XP2 declaration 0x2976d60
    virtual ~IInstance();
    // XP2 declaration 0x2976d90
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2976da0
    virtual bool InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
};

} // namespace xp2::GameCore::Game::Component

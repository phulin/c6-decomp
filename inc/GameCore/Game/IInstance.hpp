#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Component { class IInstance; }

#include "CoreComponentContainer.hpp"
#include "GameCore/Interfaces/ICore.hpp"

namespace GameCore::Game {

class IInstance : public GameCore::Interfaces::ICore, public CoreComponentContainer<GameCore::Game::Component::IInstance> {
public:
    // XP2 declaration 0x29f52a0
    IInstance() = default;
    // XP2 declaration 0x29f52d0
    // XP2 declaration 0x29f52f0
    virtual ~IInstance() = default;
};

} // namespace GameCore::Game

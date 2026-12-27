#pragma once

#include "Libraries.hpp"

namespace GameCore::Context { class Instance; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Player { class Manager; }

#include "GameCore/Game/Instance.hpp"

namespace GameCore::XP2::Game {

class Instance : public GameCore::Game::Instance {
public:
    // XP2 declaration 0x2d76b70
    Instance(GameCore::Context::Instance * pkParent);
protected:
    // XP2 declaration 0x2d76b90
    virtual GameCore::Player::Manager * CreatePlayerManager();
    // XP2 declaration 0x2d77f20
    virtual GameCore::Map::Instance * CreateMap();
    // XP2 declaration 0x2d76d20
    virtual void RegisterComponents();
    // XP2 declaration 0x2d77d80
    virtual void InitializeComponents();
    // XP2 declaration 0x2d77fa0
    virtual void DoBeginTurn();
};

} // namespace GameCore::XP2::Game

#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class Instance; }

#include "GameCore/Map/Instance.hpp"

namespace GameCore::XP2::Map {

class Instance : public GameCore::Map::Instance {
public:
    // XP2 declaration 0x2d7b570
    Instance(GameCore::Game::Instance * pkParent);
    // XP2 declaration 0x2d7b590
    virtual void RegisterComponents();
};

} // namespace GameCore::XP2::Map

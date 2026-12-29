#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Component { class IInstance; }

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

namespace GameCore::Game {

class IInstance : public GameCore::Interfaces::ICore, public CoreComponentContainer<GameCore::Game::Component::IInstance> {
public:
    // XP2 declaration 0x29f52a0
    IInstance();
    // XP2 declaration 0x29f52d0
    // XP2 declaration 0x29f52f0
    virtual ~IInstance();
};

} // namespace GameCore::Game

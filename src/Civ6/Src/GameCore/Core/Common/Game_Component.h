#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class IInstance; }

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component_Types.h"

namespace GameCore::Game::Component {

class IInstance : public CoreComponent<GameCore::Game::IInstance> {
public:
    // XP2 declaration 0x2976d30
    IInstance();
    // XP2 declaration 0x2976d50
    // XP2 declaration 0x2976d60
    virtual ~IInstance();
    // XP2 declaration 0x2976d70
    virtual void DoTurn();
    // XP2 declaration 0x2976d80
    virtual void Update();
    // XP2 declaration 0x2976d90
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2976da0
    virtual bool InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2976db0
    virtual void InitializeNewGame();
};

} // namespace GameCore::Game::Component

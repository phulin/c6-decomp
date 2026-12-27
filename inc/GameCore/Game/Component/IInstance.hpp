#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class IInstance; }

#include "CoreComponent.hpp"
#include "GameCore/Game/Component/VisualStateSequence.hpp"

namespace GameCore::Game::Component {

class IInstance : public CoreComponent<GameCore::Game::IInstance> {
public:
    // XP2 declaration 0x2976d30
    IInstance() = default;
    // XP2 declaration 0x2976d50
    // XP2 declaration 0x2976d60
    virtual ~IInstance() = default;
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

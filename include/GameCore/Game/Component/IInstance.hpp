#pragma once

#include "Simulation/Component.hpp"

namespace GameCore::Game { class IInstance; }

namespace GameCore::Game::Component {

enum class VisualStateSequence : int;

// Native base: public CoreComponent<GameCore::Game::IInstance>
class IInstance : public Simulation::Components::CoreComponent<GameCore::Game::IInstance> {
public:
    IInstance();
    ~IInstance() override = 0;
    using Simulation::Components::Component::Initialize;
    virtual void Initialize(GameCore::Game::IInstance* parent) = 0;
    // XP2 declaration 0x2976d90
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2976da0
    virtual bool InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
};

} // namespace GameCore::Game::Component

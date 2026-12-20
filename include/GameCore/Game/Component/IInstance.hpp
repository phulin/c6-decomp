#pragma once

#include "CoreComponent.hpp"
#include "Simulation/Component.hpp"

namespace GameCore::Game { class IInstance; }

namespace GameCore::Game::Component {

enum class VisualStateSequence : int;

// Native base: public CoreComponent<GameCore::Game::IInstance>
class IInstance : public CoreComponent<GameCore::Game::IInstance>, public Simulation::Components::Component {
public:
    IInstance();
    ~IInstance() override = 0;
    using Simulation::Components::Component::Initialize;
    void Initialize(GameCore::Game::IInstance* parent) override = 0;
    void Uninitialize() override { Simulation::Components::Component::Uninitialize(); }
    void Reset() override {}
    // XP2 declaration 0x2976d90
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2976da0
    virtual bool InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
};

} // namespace GameCore::Game::Component

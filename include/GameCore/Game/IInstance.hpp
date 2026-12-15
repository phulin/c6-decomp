#pragma once

#include "GameCore/Interfaces/ICore.hpp"

#include "CoreComponentContainer.hpp"

namespace Simulation::Components { struct Component; }

namespace GameCore::Game {

class IInstance : public GameCore::Interfaces::ICore, public CoreComponentContainer<Simulation::Components::Component> {
public:
    IInstance();
    ~IInstance() override = 0;
};

} // namespace GameCore::Game

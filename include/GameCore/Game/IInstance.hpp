#pragma once

#include "GameCore/Interfaces/ICore.hpp"

#include <memory>
#include <vector>

namespace Simulation::Components {

struct Component;
struct LiveEntry;

struct GameComponents {
    GameComponents();
    ~GameComponents();
    std::vector<LiveEntry> live;
    void AddComponent(std::unique_ptr<Component>, const char* name);
    [[nodiscard]] const Component* GetComponentByName(const char* name) const;
};

} // namespace Simulation::Components

namespace GameCore::Game {

class IInstance : public GameCore::Interfaces::ICore, public Simulation::Components::GameComponents {
public:
    IInstance();
    ~IInstance() override = 0;
};

} // namespace GameCore::Game

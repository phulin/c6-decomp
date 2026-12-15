#pragma once

#include "Simulation/Component.hpp"

#include <vector>

namespace GameCore::Player {

struct IInstance {
    IInstance();
    ~IInstance();
    // XP2 component indices are scoped to a game in the simulator.
    const Simulation::Components::PlayerManager* registry = nullptr;
    IInstance(const IInstance&) = delete;
    IInstance& operator=(const IInstance&) = delete;
    IInstance(IInstance&&) noexcept = default;
    IInstance& operator=(IInstance&&) noexcept;
    void Clear();
    std::vector<std::unique_ptr<Simulation::Components::Component>> regular, ai;
    [[nodiscard]] Simulation::Components::Hash GetComponentCount() const;
    [[nodiscard]] Simulation::Components::Hash GetAIComponentCount() const;
    [[nodiscard]] const Simulation::Components::Component* GetComponentByIndex(Simulation::Components::Hash) const;
    [[nodiscard]] const Simulation::Components::Component* GetAIComponentByIndex(Simulation::Components::Hash) const;
    [[nodiscard]] Simulation::Components::Component* EditComponentByIndex(Simulation::Components::Hash);
    [[nodiscard]] Simulation::Components::Component* EditAIComponentByIndex(Simulation::Components::Hash);
    void AddComponent(std::unique_ptr<Simulation::Components::Component>);
    void AddAIComponent(std::unique_ptr<Simulation::Components::Component>);

public:
    // XP2 declaration 0x2b1c630
    void Destruct();
};

} // namespace GameCore::Player

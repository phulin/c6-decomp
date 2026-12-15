#pragma once

#include "GameCore/AI/PlayerComponent.hpp"
#include "GameCore/Player/Component/IInstance.hpp"

#include <vector>

namespace GameCore::Player {

struct IInstance {
    IInstance();
    virtual ~IInstance();
    // XP2 component indices are scoped to a game in the simulator.
    const Simulation::Components::PlayerManager* registry = nullptr;
    IInstance(const IInstance&) = delete;
    IInstance& operator=(const IInstance&) = delete;
    IInstance(IInstance&&) noexcept = default;
    IInstance& operator=(IInstance&&) noexcept;
    void Clear();

    [[nodiscard]] unsigned int GetComponentCount() const;
    [[nodiscard]] unsigned int GetAIComponentCount() const;
    [[nodiscard]] const Component::IInstance* GetComponentByIndex(unsigned int) const;
    [[nodiscard]] const AI::PlayerComponent* GetAIComponentByIndex(unsigned int) const;
    [[nodiscard]] Component::IInstance* EditComponentByIndex(unsigned int);
    [[nodiscard]] AI::PlayerComponent* EditAIComponentByIndex(unsigned int);
    void AddComponent(Component::IInstance*);
    void AddComponent(AI::PlayerComponent*);

private:
    using ComponentArray = std::vector<std::unique_ptr<Component::IInstance>>;
    using AIComponentArray = std::vector<std::unique_ptr<AI::PlayerComponent>>;
    ComponentArray m_kComponents;
    AIComponentArray m_kAIComponents;
};

} // namespace GameCore::Player

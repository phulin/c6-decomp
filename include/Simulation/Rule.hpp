#pragma once

#include "Simulation/Component.hpp"

#include <memory>

namespace Simulation::Components {

// Registrations share a game-local slot across copies and vector growth.
struct RuleSlot {
    std::unique_ptr<Component> instance;
};

struct Rule : Component {
    static Component* Install(const std::shared_ptr<RuleSlot>& slot, std::unique_ptr<Component> instance);

protected:
    void ReleaseInstance();

private:
    std::weak_ptr<RuleSlot> owner;
};

} // namespace Simulation::Components

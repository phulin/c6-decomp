#pragma once

#include "Simulation/Component.hpp"

#include <memory>
#include <utility>

namespace Simulation::Components {

// Registrations share a game-local slot across copies and vector growth.
struct RuleSlot {
    std::unique_ptr<Component> instance;
};

struct Rule : Component {
    static Component* Install(const std::shared_ptr<RuleSlot>& slot, std::unique_ptr<Component> instance) {
        if (auto* rule = dynamic_cast<Rule*>(instance.get())) rule->owner = slot;
        slot->instance = std::move(instance);
        return slot->instance.get();
    }

protected:
    void ReleaseInstance() {
        if (auto slot = owner.lock(); slot && slot->instance.get() == this)
            slot->instance.reset();
    }

private:
    std::weak_ptr<RuleSlot> owner;
};

} // namespace Simulation::Components

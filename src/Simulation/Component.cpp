#include "Simulation/Component.hpp"
#include "Simulation/Rule.hpp"
#include "Simulation/Components/Entry.hpp"
#include <utility>

namespace Simulation::Components {

// Linux XP2 RVA 0x2976d70
void Component::DoTurn() {}

// Linux XP2 RVA 0x2976d80
void Component::Update() {}

void Component::Initialize() {}

void Component::InitializePlayer(Id) { Initialize(); }

void Component::ResetPlayer() {}

// Linux XP2 RVA 0x2976db0
void Component::InitializeNewGame() {}

void Component::InitializePostLoad() {}

void Component::Uninitialize() {}

Component* Rule::Install(const std::shared_ptr<RuleSlot>& slot, std::unique_ptr<Component> instance) {
    if (auto* rule = dynamic_cast<Rule*>(instance.get())) rule->owner = slot;
    slot->instance = std::move(instance);
    return slot->instance.get();
}

void Rule::ReleaseInstance() {
    if (auto slot = owner.lock(); slot && slot->instance.get() == this)
        slot->instance.reset();
}

Entry::Entry(Hash hash, std::string name, Factory create)
    : hash(hash), name(std::move(name)), create(std::move(create)) {}

} // namespace Simulation::Components

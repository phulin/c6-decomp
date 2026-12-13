#include "c6/game_effects_instance.hpp"

namespace c6::modifiers {

// Linux XP2 RVA 0x2328d60
void DatabaseUtility::Initialize(const Loaders& load) {
    if (load.modifiers) load.modifiers(modifiers);
    if (load.requirements) load.requirements(requirements);
    if (load.sets) load.sets(requirements);
}

// Linux XP2 RVA 0x23282d0
Instance::Instance(ObjectPool& pool, EffectBindings bindings)
    : pool_(pool), bindings_(std::move(bindings)), requirements_(std::move(bindings_.requirements)),
      database_(modifiers_, requirements_), metadata_(*this), text_(*this),
      combat_(&modifiers_), plots_(&modifiers_) {
    if (bindings_.bind_events) bindings_.bind_events(events_);
    if (!bindings_.modifiers.resolve) bindings_.modifiers.resolve = requirements_.Resolver();
    Initialize();
}

// Linux XP2 RVA 0x2328480
void Instance::Initialize() {
    if (bindings_.initialize_logging) bindings_.initialize_logging();
    Validation validation(*this);
    pool_.ClearObjects();
    if (bindings_.before_load) bindings_.before_load(validation);
    modifiers_.Initialize(bindings_.modifiers);
    requirements_.Initialize();
    database_.Initialize(bindings_.loaders);
    if (bindings_.after_load) bindings_.after_load(validation);
}

}  // namespace c6::modifiers


#if 0 // XP2 scaffold
// GameEffects::Instance
// XP2 pending 0x23284e0
GameEffects::Instance::~Instance() {
    throw "TODO: reconstruct 0x23284e0";
}
// XP2 pending 0x2329200
GameCore::Game::Signals & GameEffects::Instance::GetSignals() {
    throw "TODO: reconstruct 0x2329200";
}
// XP2 pending 0x2329210
const GameCore::Game::Signals & GameEffects::Instance::GetSignals() const {
    throw "TODO: reconstruct 0x2329210";
}
#endif // XP2 scaffold

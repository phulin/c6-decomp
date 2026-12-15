#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"

#include <stdexcept>

namespace Simulation::Components {

// Publish only after the concrete constructor succeeds.
template<class T, class Factory>
T* CreateRule(const std::shared_ptr<RuleSlot>& slot, Factory construct) {
    if (!slot) throw std::invalid_argument("missing rule slot");
    if (auto* instance = dynamic_cast<T*>(slot->instance.get())) return instance;
    return static_cast<T*>(Rule::Install(slot, construct()));
}

template<class T>
T* CreateRule(const std::shared_ptr<RuleSlot>& slot) {
    return CreateRule<T>(slot, [] { return std::make_unique<T>(); });
}

// XP2 loads a process singleton. The simulator keeps one slot per game.
template<class T>
T& ActiveRule(const char* name) {
    const auto* game = GameCore::Context::Globals::GetGame();
    if (game && game->components && game->components->rules) {
        auto* component = game->components->rules->GetRules(GameCore::Utilities::MakeHash(name));
        if (auto* instance = dynamic_cast<T*>(component)) return *instance;
    }
    throw std::logic_error("missing active rule service");
}

} // namespace Simulation::Components

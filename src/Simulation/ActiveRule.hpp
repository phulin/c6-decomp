#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"

#include <stdexcept>

namespace Simulation::Components {

// XP2 loads a process singleton. The simulator keeps one slot per game.
template<class T>
T& ActiveRule(const char* name) {
    const auto* game = GameCore::Context::Globals::GetGame();
    if (game && game->components && game->components->rules) {
        auto* component = game->components->rules->GetRules(GameCore::Utilities::MakeHash(name));
        auto* service = dynamic_cast<RuleService<T>*>(component);
        if (service && service->rule) return *service->rule;
    }
    throw std::logic_error("missing active rule service");
}

} // namespace Simulation::Components

#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace Simulation::SecretSocieties {

inline const GameEffects::IPlayerInterface* QueryPlayer(const GameEffects::IRequirement::Object& object) {
    // The simulator exposes read-only references to the mutable XP2 modifier objects.
    auto* target = const_cast<GameEffects::IModifierObject*>(object.get());
    return target ? target->QueryInterface<GameEffects::IPlayerInterface>() : nullptr;
}

inline const GameCore::Game::SecretSocietyManager* CurrentManager() {
    const auto* game = GameCore::Context::Globals::GetGame();
    return game && game->components ? GameCore::Game::SecretSocietyManager::Get(*game->components) : nullptr;
}

} // namespace Simulation::SecretSocieties

#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace Simulation::SecretSocieties {

const GameEffects::IPlayerInterface* QueryPlayer(const GameEffects::IRequirement::Object& object);
const GameCore::Game::SecretSocietyManager* CurrentManager();

} // namespace Simulation::SecretSocieties

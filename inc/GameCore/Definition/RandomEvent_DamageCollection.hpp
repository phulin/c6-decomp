#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomEvent_Damage; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using RandomEvent_DamageCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>;

} // namespace GameCore::Definition

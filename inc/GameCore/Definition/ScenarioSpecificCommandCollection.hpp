#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ScenarioSpecificCommand; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using ScenarioSpecificCommandCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>;

} // namespace GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GameSpeed_Turn; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using GameSpeed_TurnCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>;

} // namespace GameCore::Definition

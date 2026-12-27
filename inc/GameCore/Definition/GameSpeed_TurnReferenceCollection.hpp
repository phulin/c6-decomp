#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GameSpeed_Turn; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using GameSpeed_TurnReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>;

} // namespace GameCore::Definition

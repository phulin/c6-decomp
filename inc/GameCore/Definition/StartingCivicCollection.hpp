#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class StartingCivic; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using StartingCivicCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>;

} // namespace GameCore::Definition

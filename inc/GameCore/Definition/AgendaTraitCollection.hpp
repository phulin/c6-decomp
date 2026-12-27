#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class AgendaTrait; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using AgendaTraitCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>;

} // namespace GameCore::Definition

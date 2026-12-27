#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ExcludedGreatPersonClass; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using ExcludedGreatPersonClassCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>;

} // namespace GameCore::Definition

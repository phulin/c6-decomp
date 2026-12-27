#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ExcludedAdjacency; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using ExcludedAdjacencyCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>;

} // namespace GameCore::Definition

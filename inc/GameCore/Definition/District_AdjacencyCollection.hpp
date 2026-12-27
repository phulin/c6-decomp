#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District_Adjacency; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using District_AdjacencyCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>;

} // namespace GameCore::Definition
